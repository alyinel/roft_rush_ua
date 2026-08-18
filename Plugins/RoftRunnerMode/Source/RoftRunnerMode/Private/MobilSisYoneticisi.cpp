#include "MobilSisYoneticisi.h"

#include "Components/ExponentialHeightFogComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"

AMobilSisYoneticisi::AMobilSisYoneticisi()
{
    PrimaryActorTick.bCanEverTick = false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Kok")));
    SetActorEnableCollision(false);
}

void AMobilSisYoneticisi::BeginPlay()
{
    Super::BeginPlay();
    AyarlariUygula();
    CullingAyarlariUygula();
    if (bMesafeCullingEtkin)
    {
        GetWorldTimerManager().SetTimer(CullingTaramaZamanlayicisi, this, &AMobilSisYoneticisi::CullingAyarlariUygula,
            FMath::Max(0.1f, CullingTaramaAraligi), true);
    }
}

void AMobilSisYoneticisi::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    AyarlariUygula();
    CullingAyarlariUygula();
}

#if WITH_EDITOR
void AMobilSisYoneticisi::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);
    AyarlariUygula();
    GetWorldTimerManager().ClearTimer(CullingTaramaZamanlayicisi);
    CullingAyarlariUygula();
    if (bMesafeCullingEtkin && GetWorld() && GetWorld()->IsGameWorld())
    {
        GetWorldTimerManager().SetTimer(CullingTaramaZamanlayicisi, this,
            &AMobilSisYoneticisi::CullingAyarlariUygula, FMath::Max(0.1f, CullingTaramaAraligi), true);
    }
    PIEKopyalarinaAktar();
}

void AMobilSisYoneticisi::PIEKopyalarinaAktar()
{
    if (!GEngine || !GetWorld() || GetWorld()->WorldType != EWorldType::Editor) return;
    for (const FWorldContext& Baglam : GEngine->GetWorldContexts())
    {
        UWorld* PIEWorld = Baglam.World();
        if (!PIEWorld || PIEWorld->WorldType != EWorldType::PIE) continue;
        for (TActorIterator<AMobilSisYoneticisi> It(PIEWorld); It; ++It)
        {
            AMobilSisYoneticisi* Kopya = *It;
            Kopya->bSisiEtkinlestir = bSisiEtkinlestir;
            Kopya->bMesafeyeGoreGizle = bMesafeyeGoreGizle;
            Kopya->TamGizlemeMesafesiMetre = TamGizlemeMesafesiMetre;
            Kopya->SisGecisUzunluguMetre = SisGecisUzunluguMetre;
            Kopya->UzakligiGizlemeGucu = UzakligiGizlemeGucu;
            Kopya->EkYogunlukCarpani = EkYogunlukCarpani;
            Kopya->MesafeModuDikeyYogunlukKaybi = MesafeModuDikeyYogunlukKaybi;
            Kopya->SisBaslangicMesafesi = SisBaslangicMesafesi;
            Kopya->SisBitisMesafesi = SisBitisMesafesi;
            Kopya->SisYogunlugu = SisYogunlugu;
            Kopya->YukseklikDagilimi = YukseklikDagilimi;
            Kopya->MaksimumSisOpakligi = MaksimumSisOpakligi;
            Kopya->SisRengi = SisRengi;
            Kopya->bMesafeCullingEtkin = bMesafeCullingEtkin;
            Kopya->CullingMesafesiMetre = CullingMesafesiMetre;
            Kopya->CullingGuvenlikPayiMetre = CullingGuvenlikPayiMetre;
            Kopya->bStatikMeshleriCulla = bStatikMeshleriCulla;
            Kopya->bSkeletalMeshleriCulla = bSkeletalMeshleriCulla;
            Kopya->CullingTaramaAraligi = CullingTaramaAraligi;
            Kopya->CullingHariciEtiketi = CullingHariciEtiketi;
            Kopya->AyarlariUygula();
            Kopya->GetWorldTimerManager().ClearTimer(Kopya->CullingTaramaZamanlayicisi);
            Kopya->CullingAyarlariUygula();
            if (Kopya->bMesafeCullingEtkin)
            {
                Kopya->GetWorldTimerManager().SetTimer(Kopya->CullingTaramaZamanlayicisi, Kopya,
                    &AMobilSisYoneticisi::CullingAyarlariUygula, FMath::Max(0.1f, Kopya->CullingTaramaAraligi), true);
            }
        }
    }
}
#endif

bool AMobilSisYoneticisi::CullingIcinUygunMu(UPrimitiveComponent* Bilesen) const
{
    if (!Bilesen || Bilesen == GetRootComponent() || !Bilesen->GetOwner()) return false;
    AActor* Sahip = Bilesen->GetOwner();
    if (Sahip == this || Sahip->IsA<APawn>() || Sahip->ActorHasTag(CullingHariciEtiketi)
        || Bilesen->ComponentHasTag(CullingHariciEtiketi)) return false;

    if (Bilesen->IsA<UStaticMeshComponent>()) return bStatikMeshleriCulla;
    if (Bilesen->IsA<USkeletalMeshComponent>()) return bSkeletalMeshleriCulla;
    return false;
}

void AMobilSisYoneticisi::CullingAyarlariUygula()
{
    UWorld* World = GetWorld();
    if (!World) return;

    if (!bMesafeCullingEtkin)
    {
        for (TPair<TWeakObjectPtr<UPrimitiveComponent>, float>& Kayit : OncekiCullingMesafeleri)
        {
            if (UPrimitiveComponent* Bilesen = Kayit.Key.Get()) Bilesen->SetCullDistance(Kayit.Value);
        }
        OncekiCullingMesafeleri.Empty();
        CullingUygulananBilesenSayisi = 0;
        return;
    }

    const float UygulanacakMesafeCm = FMath::Max(1000.0f,
        (CullingMesafesiMetre + CullingGuvenlikPayiMetre) * 100.0f);
    int32 Sayac = 0;
    for (TActorIterator<AActor> It(World); It; ++It)
    {
        TInlineComponentArray<UPrimitiveComponent*> Bilesenler(*It);
        for (UPrimitiveComponent* Bilesen : Bilesenler)
        {
            if (!CullingIcinUygunMu(Bilesen)) continue;
            if (!OncekiCullingMesafeleri.Contains(Bilesen))
            {
                OncekiCullingMesafeleri.Add(Bilesen, Bilesen->LDMaxDrawDistance);
            }
            Bilesen->SetCullDistance(UygulanacakMesafeCm);
            ++Sayac;
        }
    }
    CullingUygulananBilesenSayisi = Sayac;
}

void AMobilSisYoneticisi::AyarlariUygula()
{
    UExponentialHeightFogComponent* Sis = MevcutSisiBul();
    if (!Sis) return;
    Sis->SetVisibility(bSisiEtkinlestir, true);
    const float HedefMesafeCm = FMath::Max(1000.0f, TamGizlemeMesafesiMetre * 100.0f);
    const float GecisCm = FMath::Clamp(SisGecisUzunluguMetre * 100.0f, 100.0f, HedefMesafeCm);
    const float UygulanacakBaslangic = bMesafeyeGoreGizle ? HedefMesafeCm - GecisCm : SisBaslangicMesafesi;
    const float UygulanacakYogunluk = bMesafeyeGoreGizle ? UzakligiGizlemeGucu * EkYogunlukCarpani : SisYogunlugu;
    const float UygulanacakYukseklikDagilimi = bMesafeyeGoreGizle ? MesafeModuDikeyYogunlukKaybi : YukseklikDagilimi;

    Sis->SetFogDensity(FMath::Max(0.0f, UygulanacakYogunluk));
    Sis->SetFogHeightFalloff(FMath::Max(0.001f, UygulanacakYukseklikDagilimi));
    Sis->SetStartDistance(FMath::Max(0.0f, UygulanacakBaslangic));
    Sis->SetFogCutoffDistance(bMesafeyeGoreGizle ? 0.0f : FMath::Max(0.0f, SisBitisMesafesi));
    Sis->SetFogMaxOpacity(bMesafeyeGoreGizle ? 1.0f : FMath::Clamp(MaksimumSisOpakligi, 0.0f, 1.0f));
    Sis->SetFogInscatteringColor(SisRengi);
    Sis->SetVolumetricFog(false);
}

UExponentialHeightFogComponent* AMobilSisYoneticisi::MevcutSisiBul()
{
    UWorld* World = GetWorld();
    if (!World) return nullptr;
    UExponentialHeightFogComponent* IlkBulunan = nullptr;
    for (TActorIterator<AActor> It(World); It; ++It)
    {
        if (*It == this) continue;
        TInlineComponentArray<UExponentialHeightFogComponent*> Sisler(*It);
        for (UExponentialHeightFogComponent* Sis : Sisler)
        {
            if (!Sis) continue;
            if (!IlkBulunan) IlkBulunan = Sis;
            bool bLevelVisuals = It->GetName().Contains(TEXT("LevelVisuals"), ESearchCase::IgnoreCase)
                || It->GetClass()->GetName().Contains(TEXT("LevelVisuals"), ESearchCase::IgnoreCase);
#if WITH_EDITOR
            bLevelVisuals = bLevelVisuals || It->GetActorLabel().Equals(TEXT("LevelVisuals"), ESearchCase::IgnoreCase);
#endif
            if (bLevelVisuals)
            {
                HedefSisBileseni = Sis;
                return Sis;
            }
        }
    }
    HedefSisBileseni = IlkBulunan;
    return IlkBulunan;
}
