#include "KosucuKameraYoneticisi.h"

#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"

AKosucuKameraYoneticisi::AKosucuKameraYoneticisi()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickGroup = TG_PostUpdateWork;
    SetActorEnableCollision(false);
}

void AKosucuKameraYoneticisi::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    ModifieriDogrula();
}

void AKosucuKameraYoneticisi::ModifieriDogrula()
{
    APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
    APlayerCameraManager* PCM = PC ? PC->PlayerCameraManager : nullptr;
    if (!PCM) { bCanliKameraModifierAktif = false; return; }
    if (!KameraDuzenleyici)
    {
        KameraDuzenleyici = Cast<UKosucuKameraDuzenleyici>(PCM->AddNewCameraModifier(UKosucuKameraDuzenleyici::StaticClass()));
        if (KameraDuzenleyici) KameraDuzenleyici->Yonetici = this;
    }
    bCanliKameraModifierAktif = IsValid(KameraDuzenleyici);
}

bool UKosucuKameraDuzenleyici::ModifyCamera(float DeltaTime, FMinimalViewInfo& InOutPOV)
{
    AKosucuKameraYoneticisi* KameraYoneticisi = Yonetici.Get();
    if (!KameraYoneticisi || !KameraYoneticisi->bKameraAyarlariniEtkinlestir) return false;

    const UWorld* World = KameraYoneticisi->GetWorld();
    const APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
    if (!PC || !PC->GetPawn() || (PC->GetViewTarget() != PC->GetPawn() && !KameraYoneticisi->bKameraGecisiAktif))
    {
        KameraYoneticisi->KosuHattiReferansiniSifirla();
        return false;
    }

    KameraYoneticisi->KameraGoruntusunuDuzenle(DeltaTime, InOutPOV);
    return false;
}

void AKosucuKameraYoneticisi::KameraGoruntusunuDuzenle(float DeltaTime, FMinimalViewInfo& InOutPOV) const
{
    const APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
    APawn* Oyuncu = PC ? PC->GetPawn() : nullptr;
    if (!Oyuncu) return;

    if (!bKosuHattiReferansiAlindi)
    {
        KosuHattiBaslangici = Oyuncu->GetActorLocation();
        KosuHattiIleriYonu = Oyuncu->GetActorForwardVector().GetSafeNormal();
        KosuHattiSagYonu = Oyuncu->GetActorRightVector().GetSafeNormal();
        YumusaltilmisTakipKonumu = KosuHattiBaslangici;
        bKosuHattiReferansiAlindi = true;
    }

    const FVector OyuncuKonumu = Oyuncu->GetActorLocation();
    FVector HedefTakipKonumu = OyuncuKonumu;
    if (!bSeritDegisimindeOyuncuyuTakipEt)
    {
        const float Ilerleme = FVector::DotProduct(OyuncuKonumu - KosuHattiBaslangici, KosuHattiIleriYonu);
        HedefTakipKonumu = KosuHattiBaslangici + KosuHattiIleriYonu * Ilerleme;
        HedefTakipKonumu.Z = OyuncuKonumu.Z;
    }

    YumusaltilmisTakipKonumu = FMath::VInterpTo(YumusaltilmisTakipKonumu, HedefTakipKonumu, DeltaTime, SagSolTakipYumusakligi);
    const FVector KadrajMerkezi = YumusaltilmisTakipKonumu;
    const FVector Ileri = KosuHattiIleriYonu;
    const FVector Sag = KosuHattiSagYonu;

    const FVector KameraKonumu = KadrajMerkezi - Ileri * KarakterdenUzaklik
        + Sag * SagaSolaKaydirma + FVector::UpVector * KameraYuksekligi;
    const FVector BakisHedefi = KadrajMerkezi + FVector::UpVector * BakisHedefiYuksekligi;
    const FRotator KameraRotasyonu = bKarakteriOtomatikOrtala
        ? (BakisHedefi - KameraKonumu).Rotation() + EkKameraRotasyonu
        : InOutPOV.Rotation + EkKameraRotasyonu;

    FMinimalViewInfo HedefGoruntu = InOutPOV;
    HedefGoruntu.Location = KameraKonumu;
    HedefGoruntu.Rotation = KameraRotasyonu;
    HedefGoruntu.FOV = GorusAcisi;
    HedefGoruntu.bConstrainAspectRatio = false;

    if (bKameraGecisiAktif)
    {
        KameraGecisiGecenSure += DeltaTime;
        const float HamAlfa = FMath::Clamp(KameraGecisiGecenSure / FMath::Max(0.01f, KameraGecisiToplamSure), 0.0f, 1.0f);
        const float Alfa = FMath::InterpEaseInOut(0.0f, 1.0f, HamAlfa, 2.0f);
        InOutPOV = HedefGoruntu;
        InOutPOV.Location = FMath::Lerp(KameraGecisiBaslangicGoruntusu.Location, HedefGoruntu.Location, Alfa);
        InOutPOV.Rotation = FQuat::Slerp(KameraGecisiBaslangicGoruntusu.Rotation.Quaternion(), HedefGoruntu.Rotation.Quaternion(), Alfa).Rotator();
        InOutPOV.FOV = FMath::Lerp(KameraGecisiBaslangicGoruntusu.FOV, HedefGoruntu.FOV, Alfa);
        if (HamAlfa >= 1.0f) bKameraGecisiAktif = false;
    }
    else
    {
        InOutPOV = HedefGoruntu;
    }
}

void AKosucuKameraYoneticisi::KameraGecisiniBaslat(float GecisSuresi)
{
    ModifieriDogrula();
    APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
    if (!PC || !PC->PlayerCameraManager) return;
    KameraGecisiBaslangicGoruntusu = PC->PlayerCameraManager->GetCameraCacheView();
    KameraGecisiToplamSure = FMath::Max(0.01f, GecisSuresi);
    KameraGecisiGecenSure = 0.0f;
    bKameraGecisiAktif = true;
    KosuHattiReferansiniSifirla();
}

void AKosucuKameraYoneticisi::KosuHattiReferansiniSifirla()
{
    bKosuHattiReferansiAlindi = false;
    YumusaltilmisTakipKonumu = FVector::ZeroVector;
}

#if WITH_EDITOR
void AKosucuKameraYoneticisi::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);
    PIEKopyalarinaAktar();
}

void AKosucuKameraYoneticisi::PIEKopyalarinaAktar()
{
    if (!GEngine || !GetWorld() || GetWorld()->WorldType != EWorldType::Editor) return;

    for (const FWorldContext& Baglam : GEngine->GetWorldContexts())
    {
        UWorld* PIEWorld = Baglam.World();
        if (!PIEWorld || PIEWorld->WorldType != EWorldType::PIE) continue;

        for (TActorIterator<AKosucuKameraYoneticisi> It(PIEWorld); It; ++It)
        {
            AKosucuKameraYoneticisi* PIEYonetici = *It;
            PIEYonetici->bKameraAyarlariniEtkinlestir = bKameraAyarlariniEtkinlestir;
            PIEYonetici->bKarakteriOtomatikOrtala = bKarakteriOtomatikOrtala;
            PIEYonetici->bSeritDegisimindeOyuncuyuTakipEt = bSeritDegisimindeOyuncuyuTakipEt;
            PIEYonetici->MenudenOyunaKameraGecisSuresi = MenudenOyunaKameraGecisSuresi;
            PIEYonetici->SagSolTakipYumusakligi = SagSolTakipYumusakligi;
            PIEYonetici->KarakterdenUzaklik = KarakterdenUzaklik;
            PIEYonetici->KameraYuksekligi = KameraYuksekligi;
            PIEYonetici->SagaSolaKaydirma = SagaSolaKaydirma;
            PIEYonetici->BakisHedefiYuksekligi = BakisHedefiYuksekligi;
            PIEYonetici->EkKameraRotasyonu = EkKameraRotasyonu;
            PIEYonetici->GorusAcisi = GorusAcisi;
            PIEYonetici->bPIESirasindaAnindaUygula = bPIESirasindaAnindaUygula;
            PIEYonetici->ModifieriDogrula();
        }
    }
}
#endif
