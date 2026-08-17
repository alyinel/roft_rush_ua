#include "EngelYoneticisi.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "KosucuModuBileseni.h"

AEngelYoneticisi::AEngelYoneticisi()
{
    PrimaryActorTick.bCanEverTick = true;
    Kok = CreateDefaultSubobject<USceneComponent>(TEXT("Kok"));
    SetRootComponent(Kok);
}

void AEngelYoneticisi::PostLoad()
{
    Super::PostLoad();
    VarsayilanBolgeleriOlustur();
}

void AEngelYoneticisi::PostActorCreated()
{
    Super::PostActorCreated();
    VarsayilanBolgeleriOlustur();
}

void AEngelYoneticisi::VarsayilanBolgeleriOlustur()
{
    if (!MesafeBolgeleri.IsEmpty())
    {
        return;
    }

    FEngelMesafeBolgesi& Baslangic = MesafeBolgeleri.AddDefaulted_GetRef();
    Baslangic.BolgeAdi = FText::FromString(TEXT("Başlangıç Engelleri (0 - 500 m)"));
    Baslangic.BaslangicMetresi = 0.0f;
    Baslangic.BitisMetresi = 500.0f;
    Baslangic.MinSatirAraligi = 15.0f;
    Baslangic.MaxSatirAraligi = 25.0f;
    Baslangic.BosSatirIhtimali = 0.15f;
    Baslangic.SatirdakiMaksimumEngel = 1;
    Baslangic.Engeller.AddDefaulted();

    FEngelMesafeBolgesi& Orta = MesafeBolgeleri.AddDefaulted_GetRef();
    Orta.BolgeAdi = FText::FromString(TEXT("Orta Seviye Engelleri (500 - 1500 m)"));
    Orta.BaslangicMetresi = 500.0f;
    Orta.BitisMetresi = 1500.0f;
    Orta.MinSatirAraligi = 10.0f;
    Orta.MaxSatirAraligi = 18.0f;
    Orta.BosSatirIhtimali = 0.10f;
    Orta.SatirdakiMaksimumEngel = 2;
    Orta.Engeller.AddDefaulted();

    FEngelMesafeBolgesi& Ileri = MesafeBolgeleri.AddDefaulted_GetRef();
    Ileri.BolgeAdi = FText::FromString(TEXT("İleri Seviye Engelleri (1500 m ve sonrası)"));
    Ileri.BaslangicMetresi = 1500.0f;
    Ileri.BitisMetresi = 0.0f;
    Ileri.MinSatirAraligi = 7.0f;
    Ileri.MaxSatirAraligi = 14.0f;
    Ileri.BosSatirIhtimali = 0.05f;
    Ileri.SatirdakiMaksimumEngel = 2;
    Ileri.Engeller.AddDefaulted();
}

void AEngelYoneticisi::BeginPlay()
{
    Super::BeginPlay();
    Rastgele.Initialize(bSabitTohum ? RastgeleTohum : FMath::Rand());
    SonrakiUretimMetresi = FMath::Max(FMath::Max(0.0f, IlkEngelMetresi), BaslangicGuvenliAlani);
    KosucuBileseniniBul();
}

void AEngelYoneticisi::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UKosucuModuBileseni* Kosucu = KosucuBileseni.IsValid() ? KosucuBileseni.Get() : KosucuBileseniniBul();
    if (!Kosucu)
    {
        return;
    }

    if (bKosuyuBekle && !Kosucu->bKosuyor)
    {
        return;
    }

    const float OyuncuMetresi = Kosucu->GidilenMetre;
    const float UretimSiniri = OyuncuMetresi + FMath::Max(10.0f, OndeUretmeMesafesi);
    int32 EmniyetSayaci = 0;
    while (SonrakiUretimMetresi <= UretimSiniri && ++EmniyetSayaci < 1000)
    {
        const FEngelMesafeBolgesi* Bolge = BolgeyiBul(SonrakiUretimMetresi);
        if (Bolge)
        {
            SatirUret(SonrakiUretimMetresi, *Bolge);
            SonrakiUretimMetresi += AralikSec(*Bolge);
        }
        else
        {
            SonrakiUretimMetresi += 10.0f;
        }
    }
    GeridekileriHavuzaGonder(OyuncuMetresi);
}

UKosucuModuBileseni* AEngelYoneticisi::KosucuBileseniniBul()
{
    if (!IsValid(KosucuReferansi))
    {
        if (APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr)
        {
            KosucuReferansi = PC->GetPawn();
        }
    }
    KosucuBileseni = IsValid(KosucuReferansi) ? KosucuReferansi->FindComponentByClass<UKosucuModuBileseni>() : nullptr;
    return KosucuBileseni.Get();
}

const FEngelMesafeBolgesi* AEngelYoneticisi::BolgeyiBul(float Metre) const
{
    const FEngelMesafeBolgesi* Secilen = nullptr;
    for (const FEngelMesafeBolgesi& Bolge : MesafeBolgeleri)
    {
        const bool bSonsuz = Bolge.BitisMetresi <= 0.0f;
        if (Metre >= Bolge.BaslangicMetresi && (bSonsuz || Metre < Bolge.BitisMetresi)
            && (!Secilen || Bolge.BaslangicMetresi > Secilen->BaslangicMetresi))
        {
            Secilen = &Bolge;
        }
    }
    return Secilen;
}

const FEngelMeshAyari* AEngelYoneticisi::EngelSec(const FEngelMesafeBolgesi& Bolge, int32 Serit)
{
    float Toplam = 0.0f;
    for (const FEngelMeshAyari& Engel : Bolge.Engeller)
    {
        const bool bSeritUygun = Serit == 0 ? Engel.bSolSerit : Serit == 1 ? Engel.bOrtaSerit : Engel.bSagSerit;
        if (Engel.Mesh && bSeritUygun && Engel.Agirlik > 0.0f && (!bAyniMeshTekrarlanmasin || Engel.Mesh != SonKullanilanMesh.Get()))
        {
            Toplam += Engel.Agirlik;
        }
    }
    // Tekrar filtresi tek geçerli mesh'i dışladıysa filtresiz tekrar dene.
    const bool bTekraraIzinVer = Toplam <= 0.0f;
    for (const FEngelMeshAyari& Engel : Bolge.Engeller)
    {
        const bool bSeritUygun = Serit == 0 ? Engel.bSolSerit : Serit == 1 ? Engel.bOrtaSerit : Engel.bSagSerit;
        if (Engel.Mesh && bSeritUygun && Engel.Agirlik > 0.0f && (bTekraraIzinVer || Engel.Mesh != SonKullanilanMesh.Get()))
        {
            if (bTekraraIzinVer) Toplam += Engel.Agirlik;
        }
    }
    float Secim = Rastgele.FRandRange(0.0f, Toplam);
    for (const FEngelMeshAyari& Engel : Bolge.Engeller)
    {
        const bool bSeritUygun = Serit == 0 ? Engel.bSolSerit : Serit == 1 ? Engel.bOrtaSerit : Engel.bSagSerit;
        if (!Engel.Mesh || !bSeritUygun || Engel.Agirlik <= 0.0f || (!bTekraraIzinVer && Engel.Mesh == SonKullanilanMesh.Get())) continue;
        Secim -= Engel.Agirlik;
        if (Secim <= 0.0f) return &Engel;
    }
    return nullptr;
}

UStaticMeshComponent* AEngelYoneticisi::HavuzdanAl()
{
    if (!BosHavuz.IsEmpty()) return BosHavuz.Pop(EAllowShrinking::No);
    UStaticMeshComponent* Yeni = NewObject<UStaticMeshComponent>(this);
    Yeni->SetupAttachment(Kok);
    Yeni->RegisterComponent();
    return Yeni;
}

void AEngelYoneticisi::SatirUret(float Metre, const FEngelMesafeBolgesi& Bolge)
{
    if (Bolge.Engeller.IsEmpty() || Rastgele.FRand() < FMath::Clamp(Bolge.BosSatirIhtimali, 0.0f, 1.0f)) return;
    TArray<int32> Seritler{0, 1, 2};
    for (int32 i = Seritler.Num() - 1; i > 0; --i) Seritler.Swap(i, Rastgele.RandRange(0, i));
    const int32 Adet = Rastgele.RandRange(1, FMath::Clamp(Bolge.SatirdakiMaksimumEngel, 1, 2));
    UKosucuModuBileseni* Kosucu = KosucuBileseni.Get();
    const FRotator ParkurRotasyonu = Kosucu->KosuYonunuGetir().Rotation();
    for (int32 i = 0; i < Adet; ++i)
    {
        const FEngelMeshAyari* Ayar = EngelSec(Bolge, Seritler[i]);
        if (!Ayar) continue;
        UStaticMeshComponent* Bilesen = HavuzdanAl();
        const FVector Sapma(
            Rastgele.FRandRange(-Ayar->RastgeleKonumSapmasi.X, Ayar->RastgeleKonumSapmasi.X),
            Rastgele.FRandRange(-Ayar->RastgeleKonumSapmasi.Y, Ayar->RastgeleKonumSapmasi.Y),
            Rastgele.FRandRange(-Ayar->RastgeleKonumSapmasi.Z, Ayar->RastgeleKonumSapmasi.Z));
        const FRotator RotSapma(
            Rastgele.FRandRange(-Ayar->RastgeleRotasyonSapmasi.Pitch, Ayar->RastgeleRotasyonSapmasi.Pitch),
            Rastgele.FRandRange(-Ayar->RastgeleRotasyonSapmasi.Yaw, Ayar->RastgeleRotasyonSapmasi.Yaw),
            Rastgele.FRandRange(-Ayar->RastgeleRotasyonSapmasi.Roll, Ayar->RastgeleRotasyonSapmasi.Roll));
        const FVector YerelOfset = Ayar->KonumOfseti + Sapma;
        const FRotator DunyaRotasyonu = ParkurRotasyonu + Ayar->Rotasyon + RotSapma;
        FVector DunyaKonumu = Kosucu->SeritDunyaKonumunuGetir(Seritler[i], Metre, 0.0f)
            + ParkurRotasyonu.RotateVector(YerelOfset);
        if (bZemineOtomatikOturt)
        {
            const float ZeminZ = ZeminYuksekliginiBul(DunyaKonumu);
            const float MeshAltZ = MeshAltNoktasiniHesapla(Ayar->Mesh, DunyaRotasyonu, Ayar->Olcek);
            // Konum sapmasının/ofsetinin Z değeri, otomatik oturtmadan sonra bilinçli ek yükseklik olarak korunur.
            DunyaKonumu.Z = ZeminZ - MeshAltZ + YerelOfset.Z;
        }
        Bilesen->SetStaticMesh(Ayar->Mesh);
        Bilesen->SetWorldLocationAndRotation(DunyaKonumu, DunyaRotasyonu);
        Bilesen->SetWorldScale3D(Ayar->Olcek);
        Bilesen->SetCollisionProfileName(Ayar->CarpismaProfili);
        Bilesen->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        Bilesen->SetVisibility(true, true);
        AktifEngeller.Add({Bilesen, Metre});
        SonKullanilanMesh = Ayar->Mesh;
    }
    AktifEngelSayisi = AktifEngeller.Num();
}

void AEngelYoneticisi::GeridekileriHavuzaGonder(float OyuncuMetresi)
{
    const float Sinir = OyuncuMetresi - FMath::Max(1.0f, ArkadaTemizlemeMesafesi);
    for (int32 i = AktifEngeller.Num() - 1; i >= 0; --i)
    {
        if (AktifEngeller[i].Metre >= Sinir) continue;
        UStaticMeshComponent* Bilesen = AktifEngeller[i].Bilesen;
        if (IsValid(Bilesen))
        {
            Bilesen->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Bilesen->SetVisibility(false, true);
            Bilesen->SetStaticMesh(nullptr);
            BosHavuz.Add(Bilesen);
        }
        AktifEngeller.RemoveAtSwap(i, 1, EAllowShrinking::No);
    }
    AktifEngelSayisi = AktifEngeller.Num();
}

float AEngelYoneticisi::AralikSec(const FEngelMesafeBolgesi& Bolge)
{
    const float Min = FMath::Max(1.0f, FMath::Min(Bolge.MinSatirAraligi, Bolge.MaxSatirAraligi));
    const float Max = FMath::Max(Min, FMath::Max(Bolge.MinSatirAraligi, Bolge.MaxSatirAraligi));
    return Rastgele.FRandRange(Min, Max);
}

float AEngelYoneticisi::ZeminYuksekliginiBul(const FVector& Konum) const
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return Konum.Z;
    }

    const float Arama = FMath::Max(100.0f, ZeminAramaYuksekligi);
    const FVector Baslangic(Konum.X, Konum.Y, Konum.Z + Arama);
    const FVector Bitis(Konum.X, Konum.Y, Konum.Z - Arama);
    FCollisionQueryParams Parametreler(SCENE_QUERY_STAT(EngelZeminAramasi), false, this);
    if (IsValid(KosucuReferansi))
    {
        Parametreler.AddIgnoredActor(KosucuReferansi);
    }

    FHitResult Vurus;
    return World->LineTraceSingleByChannel(Vurus, Baslangic, Bitis, ECC_Visibility, Parametreler)
        ? Vurus.ImpactPoint.Z
        : Konum.Z;
}

float AEngelYoneticisi::MeshAltNoktasiniHesapla(const UStaticMesh* Mesh, const FRotator& Rotasyon, const FVector& Olcek) const
{
    if (!Mesh)
    {
        return 0.0f;
    }

    const FBox Kutu = Mesh->GetBoundingBox();
    float EnAltZ = TNumericLimits<float>::Max();
    for (int32 X = 0; X < 2; ++X)
    {
        for (int32 Y = 0; Y < 2; ++Y)
        {
            for (int32 Z = 0; Z < 2; ++Z)
            {
                const FVector Kose(
                    X ? Kutu.Max.X : Kutu.Min.X,
                    Y ? Kutu.Max.Y : Kutu.Min.Y,
                    Z ? Kutu.Max.Z : Kutu.Min.Z);
                const FVector Donusturulmus = Rotasyon.RotateVector(Kose * Olcek);
                EnAltZ = FMath::Min(EnAltZ, Donusturulmus.Z);
            }
        }
    }
    return EnAltZ == TNumericLimits<float>::Max() ? 0.0f : EnAltZ;
}

void AEngelYoneticisi::EngelleriSifirla()
{
    for (FAktifEngel& Engel : AktifEngeller)
    {
        if (!IsValid(Engel.Bilesen)) continue;
        Engel.Bilesen->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Engel.Bilesen->SetVisibility(false, true);
        Engel.Bilesen->SetStaticMesh(nullptr);
        BosHavuz.Add(Engel.Bilesen);
    }
    AktifEngeller.Reset();
    AktifEngelSayisi = 0;
    SonKullanilanMesh.Reset();
    Rastgele.Initialize(bSabitTohum ? RastgeleTohum : FMath::Rand());
    SonrakiUretimMetresi = FMath::Max(FMath::Max(0.0f, IlkEngelMetresi), BaslangicGuvenliAlani);
}
