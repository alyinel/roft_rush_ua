#include "PuanYoneticisi.h"

#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "KosucuModuBileseni.h"

APuanYoneticisi::APuanYoneticisi()
{
    PrimaryActorTick.bCanEverTick = true;
    Kok = CreateDefaultSubobject<USceneComponent>(TEXT("Kok"));
    SetRootComponent(Kok);
}

void APuanYoneticisi::PostLoad() { Super::PostLoad(); VarsayilanBolgeleriOlustur(); }
void APuanYoneticisi::PostActorCreated() { Super::PostActorCreated(); VarsayilanBolgeleriOlustur(); }

void APuanYoneticisi::VarsayilanBolgeleriOlustur()
{
    if (!MesafeBolgeleri.IsEmpty()) return;
    FPuanMesafeBolgesi& Baslangic = MesafeBolgeleri.AddDefaulted_GetRef();
    Baslangic.BolgeAdi = FText::FromString(TEXT("Başlangıç Puanları (0 - 500 m)"));
    Baslangic.BitisMetresi = 500.0f;
    Baslangic.Puanlar.AddDefaulted();
    FPuanMesafeBolgesi& Ileri = MesafeBolgeleri.AddDefaulted_GetRef();
    Ileri.BolgeAdi = FText::FromString(TEXT("İleri Puanlar (500 m ve sonrası)"));
    Ileri.BaslangicMetresi = 500.0f;
    Ileri.BitisMetresi = 0.0f;
    Ileri.MinDiziAraligi = 12.0f;
    Ileri.MaxDiziAraligi = 24.0f;
    Ileri.DizidekiPuanSayisi = 9;
    Ileri.Puanlar.AddDefaulted();
}

void APuanYoneticisi::BeginPlay()
{
    Super::BeginPlay();
    Rastgele.Initialize(bSabitTohum ? RastgeleTohum : FMath::Rand());
    SonrakiDiziMetresi = FMath::Max(FMath::Max(0.0f, IlkPuanMetresi), BaslangicGuvenliAlani);
    KosucuBileseniniBul();
}

void APuanYoneticisi::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UKosucuModuBileseni* Kosucu = KosucuBileseni.IsValid() ? KosucuBileseni.Get() : KosucuBileseniniBul();
    if (!Kosucu) return;

    if (bKosuyuBekle && !Kosucu->bKosuyor) return;

    const float Sinir = Kosucu->GidilenMetre + FMath::Max(10.0f, OndeUretmeMesafesi);
    int32 Emniyet = 0;
    while (SonrakiDiziMetresi <= Sinir && ++Emniyet < 1000)
    {
        if (const FPuanMesafeBolgesi* Bolge = BolgeyiBul(SonrakiDiziMetresi))
        {
            if (Rastgele.FRand() >= FMath::Clamp(Bolge->BosGecmeIhtimali, 0.0f, 1.0f)) DiziUret(SonrakiDiziMetresi, *Bolge);
            const float Min = FMath::Max(1.0f, FMath::Min(Bolge->MinDiziAraligi, Bolge->MaxDiziAraligi));
            SonrakiDiziMetresi += Rastgele.FRandRange(Min, FMath::Max(Min, Bolge->MaxDiziAraligi));
        }
        else SonrakiDiziMetresi += 10.0f;
    }

    for (FPuanHavuzNesnesi& Nesne : Nesneler)
    {
        if (Nesne.bAktif && Nesne.Mesh) Nesne.Mesh->AddLocalRotation(Nesne.DonmeHizi * DeltaSeconds);
    }
    GeridekileriTemizle(Kosucu->GidilenMetre);
}

UKosucuModuBileseni* APuanYoneticisi::KosucuBileseniniBul()
{
    if (!IsValid(KosucuReferansi))
        if (APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr) KosucuReferansi = PC->GetPawn();
    KosucuBileseni = IsValid(KosucuReferansi) ? KosucuReferansi->FindComponentByClass<UKosucuModuBileseni>() : nullptr;
    return KosucuBileseni.Get();
}

const FPuanMesafeBolgesi* APuanYoneticisi::BolgeyiBul(float Metre) const
{
    const FPuanMesafeBolgesi* Sonuc = nullptr;
    for (const FPuanMesafeBolgesi& Bolge : MesafeBolgeleri)
        if (Metre >= Bolge.BaslangicMetresi && (Bolge.BitisMetresi <= 0.0f || Metre < Bolge.BitisMetresi)
            && (!Sonuc || Bolge.BaslangicMetresi > Sonuc->BaslangicMetresi)) Sonuc = &Bolge;
    return Sonuc;
}

const FPuanMeshAyari* APuanYoneticisi::PuanSec(const FPuanMesafeBolgesi& Bolge, int32 Serit)
{
    float Toplam = 0.0f;
    for (const FPuanMeshAyari& P : Bolge.Puanlar)
        if (P.Mesh && P.Agirlik > 0.0f && (Serit == 0 ? P.bSolSerit : Serit == 1 ? P.bOrtaSerit : P.bSagSerit)) Toplam += P.Agirlik;
    float Secim = Rastgele.FRandRange(0.0f, Toplam);
    for (const FPuanMeshAyari& P : Bolge.Puanlar)
    {
        if (!P.Mesh || P.Agirlik <= 0.0f || !(Serit == 0 ? P.bSolSerit : Serit == 1 ? P.bOrtaSerit : P.bSagSerit)) continue;
        Secim -= P.Agirlik;
        if (Secim <= 0.0f) return &P;
    }
    return nullptr;
}

FPuanHavuzNesnesi& APuanYoneticisi::HavuzdanAl()
{
    for (FPuanHavuzNesnesi& N : Nesneler) if (!N.bAktif) return N;
    FPuanHavuzNesnesi& Yeni = Nesneler.AddDefaulted_GetRef();
    Yeni.ToplamaAlani = NewObject<USphereComponent>(this);
    Yeni.ToplamaAlani->SetupAttachment(Kok);
    Yeni.ToplamaAlani->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Yeni.ToplamaAlani->SetCollisionResponseToAllChannels(ECR_Ignore);
    Yeni.ToplamaAlani->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Yeni.ToplamaAlani->SetGenerateOverlapEvents(true);
    Yeni.ToplamaAlani->OnComponentBeginOverlap.AddDynamic(this, &APuanYoneticisi::ToplamaAlaninaGirildi);
    Yeni.ToplamaAlani->RegisterComponent();
    Yeni.Mesh = NewObject<UStaticMeshComponent>(this);
    Yeni.Mesh->SetupAttachment(Yeni.ToplamaAlani);
    Yeni.Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Yeni.Mesh->RegisterComponent();
    return Yeni;
}

void APuanYoneticisi::DiziUret(float BaslangicMetresi, const FPuanMesafeBolgesi& Bolge)
{
    if (Bolge.Puanlar.IsEmpty()) return;
    const int32 Serit = Rastgele.RandRange(0, 2);
    EPuanDizilimTipi Tip = Bolge.DizilimTipi;
    if (Tip == EPuanDizilimTipi::Rastgele) Tip = static_cast<EPuanDizilimTipi>(Rastgele.RandRange(0, 3));
    const int32 Adet = FMath::Clamp(Bolge.DizidekiPuanSayisi, 1, 30);
    for (int32 i = 0; i < Adet; ++i)
    {
        const FPuanMeshAyari* Ayar = PuanSec(Bolge, Serit);
        if (!Ayar) return;
        const float Alfa = Adet > 1 ? static_cast<float>(i) / (Adet - 1) : 0.0f;
        float EkZ = 0.0f;
        if (Tip == EPuanDizilimTipi::Yukselen) EkZ = Alfa * Bolge.EkYukseklik;
        else if (Tip == EPuanDizilimTipi::Alcalan) EkZ = (1.0f - Alfa) * Bolge.EkYukseklik;
        else if (Tip == EPuanDizilimTipi::ZiplamaYayi) EkZ = FMath::Sin(Alfa * PI) * Bolge.EkYukseklik;
        const float Metre = BaslangicMetresi + i * FMath::Max(0.5f, Bolge.PuanlarArasiMesafe);
        FVector Konum = KosucuBileseni->SeritDunyaKonumunuGetir(Serit, Metre, 0.0f);
        Konum.Z = YuzeyZBul(Konum, Bolge.bYuzeyiTakipEt) + Bolge.TemelYukseklik + EkZ;
        FPuanHavuzNesnesi& N = HavuzdanAl();
        N.bAktif = true; N.Metre = Metre; N.Deger = FMath::Max(1, Ayar->PuanDegeri); N.DonmeHizi = Ayar->DonmeHizi;
        N.ToplamaAlani->SetWorldLocation(Konum);
        N.ToplamaAlani->SetSphereRadius(FMath::Max(1.0f, Ayar->ToplamaYaricapi));
        N.ToplamaAlani->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
        N.ToplamaAlani->SetVisibility(true);
        N.Mesh->SetStaticMesh(Ayar->Mesh);
        N.Mesh->SetRelativeLocationAndRotation(FVector::ZeroVector, Ayar->TemelRotasyon);
        N.Mesh->SetRelativeScale3D(Ayar->Olcek);
        N.Mesh->SetVisibility(true, true);
    }
    AktifPuanSayisi = 0;
    for (const FPuanHavuzNesnesi& N : Nesneler) if (N.bAktif) ++AktifPuanSayisi;
}

float APuanYoneticisi::YuzeyZBul(const FVector& Konum, bool bYuzeyiTakipEt) const
{
    if (!bYuzeyiTakipEt || !GetWorld()) return KosucuBileseni.IsValid() ? KosucuBileseni->ParkurBaslangicMerkeziniGetir().Z : Konum.Z;
    const float Arama = FMath::Max(100.0f, YuzeyAramaYuksekligi);
    FCollisionQueryParams Params(SCENE_QUERY_STAT(PuanYuzeyAramasi), false, this);
    if (KosucuReferansi) Params.AddIgnoredActor(KosucuReferansi);
    FHitResult Hit;
    return GetWorld()->LineTraceSingleByChannel(Hit, Konum + FVector::UpVector * Arama, Konum - FVector::UpVector * Arama, ECC_Visibility, Params)
        ? Hit.ImpactPoint.Z : Konum.Z;
}

void APuanYoneticisi::ToplamaAlaninaGirildi(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor || OtherActor != KosucuReferansi) return;
    for (FPuanHavuzNesnesi& N : Nesneler)
        if (N.bAktif && N.ToplamaAlani == OverlappedComponent) { PuanEkle(N.Deger); HavuzaGonder(N); break; }
}

void APuanYoneticisi::PuanEkle(int32 Miktar)
{
    if (Miktar <= 0) return;
    ToplamPuan += Miktar;
    PuanToplandi.Broadcast(Miktar, ToplamPuan);
}

void APuanYoneticisi::HavuzaGonder(FPuanHavuzNesnesi& N)
{
    N.bAktif = false;
    N.ToplamaAlani->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    N.Mesh->SetVisibility(false, true);
    N.Mesh->SetStaticMesh(nullptr);
    AktifPuanSayisi = FMath::Max(0, AktifPuanSayisi - 1);
}

void APuanYoneticisi::GeridekileriTemizle(float OyuncuMetresi)
{
    const float Sinir = OyuncuMetresi - FMath::Max(1.0f, ArkadaTemizlemeMesafesi);
    for (FPuanHavuzNesnesi& N : Nesneler) if (N.bAktif && N.Metre < Sinir) HavuzaGonder(N);
}

void APuanYoneticisi::PuanSisteminiSifirla()
{
    for (FPuanHavuzNesnesi& N : Nesneler) if (N.bAktif) HavuzaGonder(N);
    ToplamPuan = 0; AktifPuanSayisi = 0;
    Rastgele.Initialize(bSabitTohum ? RastgeleTohum : FMath::Rand());
    SonrakiDiziMetresi = FMath::Max(FMath::Max(0.0f, IlkPuanMetresi), BaslangicGuvenliAlani);
}
