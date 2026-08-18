#include "KosucuModuBileseni.h"

#include "DefaultMovementSet/Settings/CommonLegacyMovementSettings.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "MovementMode.h"
#include "MoverComponent.h"
#include "MoverDataModelTypes.h"
#include "UserDefinedStructSupport.h"
#include "UObject/UnrealType.h"

namespace
{
    constexpr float VarsayilanHiz = 450.0f;
    constexpr float DahiliTakipIvmesi = 50000.0f;
    constexpr float DahiliDonusHizi = 720.0f;
}

UKosucuModuBileseni::UKosucuModuBileseni()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bStartWithTickEnabled = true;
}

void UKosucuModuBileseni::BeginPlay()
{
    Super::BeginPlay();
    BaslangicReferansiniOlustur();
    MoverAyarlariniUygula();
}

void UKosucuModuBileseni::AyarlariUygula(const FKosucuModuAyarlari& YeniAyarlar)
{
    Ayarlar = YeniAyarlar;
    Ayarlar.SeritSayisi = 3;
    Ayarlar.BaslangicSeridi = FMath::Clamp(Ayarlar.BaslangicSeridi, 0, 2);
    Ayarlar.HizSeviyeleri.Sort([](const FKosucuHizSeviyesi& A, const FKosucuHizSeviyesi& B)
    {
        return A.BaslangicMetresi < B.BaslangicMetresi;
    });

    GuncelSerit = Ayarlar.BaslangicSeridi;
    GuncelSeviye = 0;
    GuncelHiz = VarsayilanHiz;
    HedefHiz = VarsayilanHiz;
    AnimasyonDurumu = EKosucuAnimasyonDurumu::NormalKosu;
    if (!Ayarlar.HizSeviyeleri.IsEmpty())
    {
        const FKosucuHizSeviyesi& IlkSeviye = Ayarlar.HizSeviyeleri[0];
        GuncelHiz = IlkSeviye.HedefHiz;
        HedefHiz = IlkSeviye.HedefHiz;
        AnimasyonDurumu = IlkSeviye.AnimasyonDurumu;

        for (int32 Index = 0; Index < Ayarlar.HizSeviyeleri.Num(); ++Index)
        {
            if (Ayarlar.HizSeviyeleri[Index].BaslangicMetresi <= KINDA_SMALL_NUMBER)
            {
                GuncelSeviye = Index;
                GuncelHiz = Ayarlar.HizSeviyeleri[Index].HedefHiz;
                HedefHiz = GuncelHiz;
                AnimasyonDurumu = Ayarlar.HizSeviyeleri[Index].AnimasyonDurumu;
            }
        }
    }
    bKosuyor = false;
    bOtomatikBaslatildi = false;
    BaslangicReferansiniOlustur();
    MoverAyarlariniUygula();
}

void UKosucuModuBileseni::BaslangicReferansiniOlustur()
{
    AActor* Sahip = GetOwner();
    if (!IsValid(Sahip))
    {
        return;
    }

    BaslangicKonumu = Sahip->GetActorLocation();
    KosuYonu = Sahip->GetActorForwardVector().GetSafeNormal2D();
    if (KosuYonu.IsNearlyZero())
    {
        KosuYonu = FVector::ForwardVector;
    }
    SagYonu = FVector::CrossProduct(FVector::UpVector, KosuYonu).GetSafeNormal();
    ParkurMerkezKonumu = BaslangicKonumu - SagYonu * SeritOfsetiniHesapla(GuncelSerit);
    bReferansHazir = true;

    if (!MoverBileseni.IsValid())
    {
        MoverBileseni = Sahip->FindComponentByClass<UMoverComponent>();
    }
}

void UKosucuModuBileseni::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!Ayarlar.bKosucuModuAktif || !IsValid(GetOwner()))
    {
        return;
    }

    if (!bReferansHazir)
    {
        BaslangicReferansiniOlustur();
    }

    GecenSure += DeltaTime;
    if (Ayarlar.bOtomatikBaslat && !bOtomatikBaslatildi && GecenSure >= Ayarlar.BaslangicGecikmesi)
    {
        bOtomatikBaslatildi = true;
        KosuyuBaslat();
    }

    const FVector YerDegisimi = GetOwner()->GetActorLocation() - BaslangicKonumu;
    const float IleriSantimetre = FVector::DotProduct(YerDegisimi, KosuYonu);
    const float OlculenSantimetre = Ayarlar.bSadeceIleriMesafeyiSay ? FMath::Max(0.0f, IleriSantimetre) : FMath::Abs(IleriSantimetre);
    GidilenMetre = OlculenSantimetre / 100.0f;
    if (!bIlkMetreDogrulandi && GidilenMetre >= 1.0f)
    {
        bIlkMetreDogrulandi = true;
        const float GercekHiz = FVector::DotProduct(GetOwner()->GetVelocity(), KosuYonu);
        UE_LOG(LogTemp, Display, TEXT("Koşucu Modu hareket doğrulandı: %.1f metre | ayarlanan %.0f cm/s | gerçek %.0f cm/s"),
            GidilenMetre, GuncelHiz, GercekHiz);
    }

    if (!bKararliHizDogrulandi && bKosuyor && GecenSure >= Ayarlar.BaslangicGecikmesi + 2.0f)
    {
        bKararliHizDogrulandi = true;
        const float GercekHiz = FVector::DotProduct(GetOwner()->GetVelocity(), KosuYonu);
        UE_LOG(LogTemp, Display, TEXT("Koşucu Modu kararlı hız doğrulaması: ayarlanan %.0f cm/s | hedef %.0f cm/s | gerçek %.0f cm/s"),
            GuncelHiz, HedefHiz, GercekHiz);
    }

    HizSeviyesiniGuncelle(DeltaTime);
    SeritKontrolunuGuncelle(DeltaTime);
    MoverAyarlariniUygula();
    SprintDurumunuUygula();
}

void UKosucuModuBileseni::HizSeviyesiniGuncelle(float DeltaTime)
{
    int32 YeniSeviye = 0;
    float YeniHedefHiz = VarsayilanHiz;
    float YeniGecisSuresi = 0.5f;
    EKosucuAnimasyonDurumu YeniDurum = EKosucuAnimasyonDurumu::NormalKosu;

    if (!Ayarlar.HizSeviyeleri.IsEmpty())
    {
        YeniHedefHiz = Ayarlar.HizSeviyeleri[0].HedefHiz;
        YeniGecisSuresi = Ayarlar.HizSeviyeleri[0].HizaGecisSuresi;
        YeniDurum = Ayarlar.HizSeviyeleri[0].AnimasyonDurumu;
    }

    for (int32 Index = 0; Index < Ayarlar.HizSeviyeleri.Num(); ++Index)
    {
        const FKosucuHizSeviyesi& Seviye = Ayarlar.HizSeviyeleri[Index];
        if (GidilenMetre + KINDA_SMALL_NUMBER >= Seviye.BaslangicMetresi)
        {
            YeniSeviye = Index;
            YeniHedefHiz = Seviye.HedefHiz;
            YeniGecisSuresi = Seviye.HizaGecisSuresi;
            YeniDurum = Seviye.AnimasyonDurumu;
        }
    }

    if (Ayarlar.bSonSeviyedenSonraHizlan && !Ayarlar.HizSeviyeleri.IsEmpty())
    {
        const FKosucuHizSeviyesi& SonSeviye = Ayarlar.HizSeviyeleri.Last();
        const float SonrakiMetre = FMath::Max(0.0f, GidilenMetre - SonSeviye.BaslangicMetresi);
        YeniHedefHiz += (SonrakiMetre / 100.0f) * Ayarlar.HerYuzMetredeEkHiz;
    }

    HedefHiz = FMath::Max(0.0f, YeniHedefHiz);
    AktifSeviyeGecisSuresi = FMath::Max(0.01f, YeniGecisSuresi);

    if (YeniSeviye != GuncelSeviye || YeniDurum != AnimasyonDurumu)
    {
        GuncelSeviye = YeniSeviye;
        AnimasyonDurumu = YeniDurum;
        HizSeviyesiDegisti.Broadcast(GuncelSeviye, AnimasyonDurumu);
    }

    const float GecisHizi = 5.0f / AktifSeviyeGecisSuresi;
    GuncelHiz = bKosuyor
        ? FMath::FInterpTo(GuncelHiz, HedefHiz, DeltaTime, GecisHizi)
        : FMath::FInterpTo(GuncelHiz, 0.0f, DeltaTime, GecisHizi);
}

void UKosucuModuBileseni::SeritKontrolunuGuncelle(float DeltaTime)
{
    if (!bKosuyor)
    {
        IstekHizi = FVector::ZeroVector;
        return;
    }

    if (APlayerController* Kontrolcu = OyuncuKontrolcusunuBul())
    {
        MobilDokunmatigiGuncelle(Kontrolcu);
        const bool bSol = Kontrolcu->WasInputKeyJustPressed(Ayarlar.SolSeritTusu)
            || Kontrolcu->WasInputKeyJustPressed(Ayarlar.AlternatifSolTusu)
            || Kontrolcu->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Left);
        const bool bSag = Kontrolcu->WasInputKeyJustPressed(Ayarlar.SagSeritTusu)
            || Kontrolcu->WasInputKeyJustPressed(Ayarlar.AlternatifSagTusu)
            || Kontrolcu->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Right);

        if (bSol && !bSag)
        {
            SolSerideGec();
        }
        else if (bSag && !bSol)
        {
            SagSerideGec();
        }

        if (Kontrolcu->WasInputKeyJustPressed(Ayarlar.ZiplamaTusu)) bMobilZiplamaIstegi = true;
    }

    if (!Ayarlar.bBaslangicYonunuKilitle)
    {
        KosuYonu = GetOwner()->GetActorForwardVector().GetSafeNormal2D();
        SagYonu = FVector::CrossProduct(FVector::UpVector, KosuYonu).GetSafeNormal();
    }

    const FVector MerkezeGoreKonum = GetOwner()->GetActorLocation() - ParkurMerkezKonumu;
    const float GuncelYanalOfset = FVector::DotProduct(MerkezeGoreKonum, SagYonu);
    const float HedefYanalOfset = SeritOfsetiniHesapla(GuncelSerit);
    const float YanalHata = HedefYanalOfset - GuncelYanalOfset;
    const float GecisKazanci = FMath::Max(Ayarlar.SeritMerkezlemeSertligi, 2.0f / FMath::Max(0.05f, Ayarlar.SeritGecisSuresi));
    float YanalHiz = FMath::Clamp(YanalHata * GecisKazanci, -Ayarlar.MaksimumSeritGecisHizi, Ayarlar.MaksimumSeritGecisHizi);
    if (FMath::Abs(YanalHata) < 0.5f)
    {
        YanalHiz = 0.0f;
    }

    IstekHizi = KosuYonu * GuncelHiz + SagYonu * YanalHiz;
}

void UKosucuModuBileseni::MobilDokunmatigiGuncelle(APlayerController* Kontrolcu)
{
    if (!Ayarlar.bMobilKaydirmaKontrolleri || !Kontrolcu) return;
    float X = 0.0f, Y = 0.0f;
    bool bBasili = false;
    Kontrolcu->GetInputTouchState(ETouchIndex::Touch1, X, Y, bBasili);
    const FVector2D Konum(X, Y);

    if (bBasili && !bDokunmaAktif)
    {
        bDokunmaAktif = true;
        DokunmaBaslangici = Konum;
        return;
    }
    if (bBasili || !bDokunmaAktif) return;

    bDokunmaAktif = false;
    const FVector2D Fark = Konum - DokunmaBaslangici;
    if (Fark.Size() < Ayarlar.EnAzKaydirmaMesafesi) return;
    if (FMath::Abs(Fark.X) > FMath::Abs(Fark.Y))
    {
        if (Fark.X < 0.0f) SolSerideGec(); else SagSerideGec();
    }
    else if (Fark.Y < 0.0f)
    {
        bMobilZiplamaIstegi = true;
    }
}

void UKosucuModuBileseni::ProduceInput_Implementation(int32 SimTimeMs, FMoverInputCmdContext& InputCmdResult)
{
    if (!Ayarlar.bKosucuModuAktif || !bKosuyor)
    {
        return;
    }

    FCharacterDefaultInputs& Inputs = InputCmdResult.InputCollection.FindOrAddMutableDataByType<FCharacterDefaultInputs>();
    Inputs.SetMoveInput(EMoveInputType::Velocity, IstekHizi);
    Inputs.OrientationIntent = KosuYonu;
    Inputs.ControlRotation = KosuYonu.Rotation();
    Inputs.bIsJumpJustPressed = bMobilZiplamaIstegi;
    Inputs.bIsJumpPressed = bMobilZiplamaIstegi;
    bMobilZiplamaIstegi = false;

    // SandboxCharacter'ın normal giriş üreticisi özel S_MoverCustomInputs
    // verisini daha önce koleksiyona ekler. Gait'i burada en son biz yazarız:
    // 0 Walk, 1 Run (W ile varsayılan koşu), 2 Sprint.
    const int64 GaitDegeri = AnimasyonDurumu == EKosucuAnimasyonDurumu::NormalKosu ? 0
        : AnimasyonDurumu == EKosucuAnimasyonDurumu::HizliKosu ? 1
        : 2;

    for (const TSharedPtr<FMoverDataStructBase>& Veri : InputCmdResult.InputCollection.GetDataArray())
    {
        FMoverDataStructBase* TemelVeri = Veri.Get();
        if (!TemelVeri || TemelVeri->GetScriptStruct() != FMoverUserDefinedDataStruct::StaticStruct())
        {
            continue;
        }

        FMoverUserDefinedDataStruct* KullaniciVerisi = static_cast<FMoverUserDefinedDataStruct*>(TemelVeri);
        const UScriptStruct* VeriTuru = KullaniciVerisi->StructInstance.GetScriptStruct();
        uint8* VeriBellek = KullaniciVerisi->StructInstance.GetMutableMemory();
        if (!VeriTuru || !VeriBellek || !VeriTuru->GetName().Contains(TEXT("S_MoverCustomInputs")))
        {
            continue;
        }

        for (TFieldIterator<FProperty> It(VeriTuru); It; ++It)
        {
            if (!It->GetName().StartsWith(TEXT("Gait")))
            {
                continue;
            }

            void* DegerAdresi = It->ContainerPtrToValuePtr<void>(VeriBellek);
            if (FEnumProperty* EnumOzelligi = CastField<FEnumProperty>(*It))
            {
                EnumOzelligi->GetUnderlyingProperty()->SetIntPropertyValue(DegerAdresi, GaitDegeri);
            }
            else if (FByteProperty* ByteOzelligi = CastField<FByteProperty>(*It))
            {
                ByteOzelligi->SetPropertyValue(DegerAdresi, static_cast<uint8>(GaitDegeri));
            }
            break;
        }
    }
}

void UKosucuModuBileseni::MoverAyarlariniUygula()
{
    if (!MoverBileseni.IsValid() && IsValid(GetOwner()))
    {
        MoverBileseni = GetOwner()->FindComponentByClass<UMoverComponent>();
    }

    if (UMoverComponent* Mover = MoverBileseni.Get())
    {
        if (UCommonLegacyMovementSettings* HareketAyarlari = Mover->FindSharedSettings_Mutable<UCommonLegacyMovementSettings>())
        {
            HareketAyarlari->MaxSpeed = FMath::Max(5000.0f, HedefHiz + Ayarlar.MaksimumSeritGecisHizi);
            HareketAyarlari->Acceleration = DahiliTakipIvmesi;
            HareketAyarlari->Deceleration = DahiliTakipIvmesi;
            HareketAyarlari->TurningRate = DahiliDonusHizi;
            HareketAyarlari->JumpUpwardsSpeed = Ayarlar.ZiplamaYukariHizi;
            HareketAyarlari->bUseAccelerationForVelocityMove = true;
        }

        GameAnimationSampleHizSiniriniUygula();
    }
}

void UKosucuModuBileseni::GameAnimationSampleHizSiniriniUygula()
{
    UMoverComponent* Mover = MoverBileseni.Get();
    if (!Mover)
    {
        return;
    }

    // Game Animation Sample'ın BP_MovementMode_Walking Blueprint'i, Mover'ın
    // ortak MaxSpeed değerinin üstüne kendi Walk/Run/Sprint hızını yazar.
    // Görsel animasyon durumunu koruyup bütün gait sınırlarını yöneticideki
    // anlık hıza eşitleyerek Details değerlerini tek yetkili kaynak yapıyoruz.
    const float UygulanacakHiz = bKosuyor ? GuncelHiz : 0.0f;
    for (const TPair<FName, TObjectPtr<UBaseMovementMode>>& Cift : Mover->MovementModes)
    {
        UBaseMovementMode* Mod = Cift.Value.Get();
        if (!IsValid(Mod))
        {
            continue;
        }

        for (TFieldIterator<FNumericProperty> It(Mod->GetClass()); It; ++It)
        {
            const FString Ad = It->GetName();
            const bool bHizAlani = Ad.StartsWith(TEXT("WalkSpeed"))
                || Ad.StartsWith(TEXT("RunSpeed"))
                || Ad.StartsWith(TEXT("SprintSpeed"))
                || Ad.StartsWith(TEXT("CrouchSpeed"))
                || Ad.StartsWith(TEXT("MaxSpeedOverride"));
            const bool bIvmeAlani = Ad.StartsWith(TEXT("WalkAcceleration"))
                || Ad.StartsWith(TEXT("RunAcceleration"))
                || Ad.StartsWith(TEXT("SprintAcceleration"));

            if (It->IsFloatingPoint() && (bHizAlani || bIvmeAlani))
            {
                void* DegerAdresi = It->ContainerPtrToValuePtr<void>(Mod);
                It->SetFloatingPointPropertyValue(DegerAdresi, bHizAlani ? UygulanacakHiz : DahiliTakipIvmesi);
            }
        }
    }
}

void UKosucuModuBileseni::SprintDurumunuUygula()
{
    AActor* Sahip = GetOwner();
    if (!IsValid(Sahip))
    {
        return;
    }

    FStructProperty* GirisDurumuOzelligi = FindFProperty<FStructProperty>(Sahip->GetClass(), TEXT("PlayerInputState"));
    if (!GirisDurumuOzelligi)
    {
        return;
    }

    void* GirisDurumu = GirisDurumuOzelligi->ContainerPtrToValuePtr<void>(Sahip);
    const bool bSprint = bKosuyor && AnimasyonDurumu == EKosucuAnimasyonDurumu::Sprint;
    const bool bYurume = bKosuyor && AnimasyonDurumu == EKosucuAnimasyonDurumu::NormalKosu;

    for (TFieldIterator<FBoolProperty> It(GirisDurumuOzelligi->Struct); It; ++It)
    {
        const FString Ad = It->GetName();
        if (Ad.StartsWith(TEXT("WantsToSprint")))
        {
            It->SetPropertyValue_InContainer(GirisDurumu, bSprint);
        }
        else if (Ad.StartsWith(TEXT("WantsToWalk")))
        {
            It->SetPropertyValue_InContainer(GirisDurumu, bYurume);
        }
    }
}

APlayerController* UKosucuModuBileseni::OyuncuKontrolcusunuBul() const
{
    const APawn* Pawn = Cast<APawn>(GetOwner());
    return Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
}

float UKosucuModuBileseni::SeritOfsetiniHesapla(int32 Serit) const
{
    const float OrtaSerit = (Ayarlar.SeritSayisi - 1) * 0.5f;
    return (FMath::Clamp(Serit, 0, Ayarlar.SeritSayisi - 1) - OrtaSerit) * Ayarlar.SeritAraligi;
}

FVector UKosucuModuBileseni::SeritDunyaKonumunuGetir(int32 Serit, float IleriMetre, float Yukseklik) const
{
    return ParkurMerkezKonumu
        + KosuYonu * (IleriMetre * 100.0f)
        + SagYonu * SeritOfsetiniHesapla(Serit)
        + FVector::UpVector * Yukseklik;
}

void UKosucuModuBileseni::KosuyuBaslat()
{
    if (!Ayarlar.bKosucuModuAktif)
    {
        return;
    }
    bKosuyor = true;
    if (GuncelHiz <= KINDA_SMALL_NUMBER)
    {
        GuncelHiz = HedefHiz;
    }
}

void UKosucuModuBileseni::KosuyuDurdur()
{
    bKosuyor = false;
    IstekHizi = FVector::ZeroVector;
    SprintDurumunuUygula();
}

void UKosucuModuBileseni::KosuyuSifirla()
{
    GecenSure = 0.0f;
    GidilenMetre = 0.0f;
    GuncelSerit = Ayarlar.BaslangicSeridi;
    bIlkMetreDogrulandi = false;
    bKararliHizDogrulandi = false;
    AyarlariUygula(Ayarlar);
    BaslangicReferansiniOlustur();
}

void UKosucuModuBileseni::SolSerideGec()
{
    SerideGec(GuncelSerit - 1);
}

void UKosucuModuBileseni::SagSerideGec()
{
    SerideGec(GuncelSerit + 1);
}

void UKosucuModuBileseni::SerideGec(int32 YeniSerit)
{
    const int32 SinirliSerit = FMath::Clamp(YeniSerit, 0, Ayarlar.SeritSayisi - 1);
    if (SinirliSerit != GuncelSerit)
    {
        GuncelSerit = SinirliSerit;
        SeritDegisti.Broadcast(GuncelSerit);
    }
}
