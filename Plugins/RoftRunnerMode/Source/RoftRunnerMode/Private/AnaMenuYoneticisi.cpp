#include "AnaMenuYoneticisi.h"

#include "AnaMenuWidget.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimSequenceBase.h"
#include "Camera/CameraActor.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "KosucuModuBileseni.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Camera/CameraComponent.h"
#include "KosucuKameraYoneticisi.h"

AAnaMenuYoneticisi::AAnaMenuYoneticisi()
{
    PrimaryActorTick.bCanEverTick = false;
    Kok = CreateDefaultSubobject<USceneComponent>(TEXT("Kok"));
    SetRootComponent(Kok);
    VitrinKarakteri = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("VitrinKarakteri"));
    VitrinKarakteri->SetupAttachment(Kok);
    VitrinKarakteri->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    VitrinKarakteri->SetVisibleInSceneCaptureOnly(true);
    KarakterYakalamaKamerasi = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("KarakterYakalamaKamerasi"));
    KarakterYakalamaKamerasi->SetupAttachment(Kok);
    KarakterYakalamaKamerasi->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
    KarakterYakalamaKamerasi->CaptureSource = ESceneCaptureSource::SCS_FinalColorHDR;
    KarakterYakalamaKamerasi->ShowFlags.SetAtmosphere(false);
    KarakterYakalamaKamerasi->ShowFlags.SetFog(false);
    KarakterYakalamaKamerasi->ShowFlags.SetVolumetricFog(false);
    KarakterYakalamaKamerasi->ShowFlags.SetCloud(false);
    KarakterYakalamaKamerasi->bCaptureEveryFrame = true;
    KarakterYakalamaKamerasi->bCaptureOnMovement = true;
    KarakterYakalamaKamerasi->FOVAngle = 35.0f;
    MenuWidgetSinifi = UAnaMenuWidget::StaticClass();
}

void AAnaMenuYoneticisi::BeginPlay()
{
    Super::BeginPlay();
    OtomatikKurulumuYap();
    KarakterRenderTarget = NewObject<UTextureRenderTarget2D>(this, TEXT("MenuKarakterRenderTarget"));
    KarakterRenderTarget->RenderTargetFormat = ETextureRenderTargetFormat::RTF_RGBA16f;
    KarakterRenderTarget->ClearColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.0f);
    KarakterRenderTarget->InitAutoFormat(FMath::Clamp(KarakterRenderGenisligi, 256, 2048), FMath::Clamp(KarakterRenderYuksekligi, 256, 2048));
    KarakterRenderTarget->UpdateResourceImmediate(true);
    KarakterYakalamaKamerasi->TextureTarget = KarakterRenderTarget;
    KarakterYakalamaKamerasi->ShowOnlyComponents.Reset();
    KarakterYakalamaKamerasi->ShowOnlyComponent(VitrinKarakteri);
    if (MenuWidgetSinifi == UAnaMenuWidget::StaticClass())
    {
        if (UClass* HazirTasarim = LoadClass<UAnaMenuWidget>(nullptr, TEXT("/Game/UI/WBP_AnaMenu.WBP_AnaMenu_C")))
        {
            MenuWidgetSinifi = HazirTasarim;
        }
    }
    SeciliKarakter = FMath::Clamp(BaslangicKarakteri, 0, FMath::Max(0, MenuKarakterleri.Num() - 1));
    KarakteriUygula(false);
    if (bOtomatikMenuyuAc) MenuyuAc();
}

void AAnaMenuYoneticisi::OtomatikKurulumuYap()
{
    APlayerController* PC = OyuncuKontrolcusunuGetir();
    APawn* Pawn = PC ? PC->GetPawn() : nullptr;
    if (!Pawn) return;

    USkeletalMeshComponent* OyuncuMesh = Pawn->FindComponentByClass<USkeletalMeshComponent>();
    if (MenuKarakterleri.IsEmpty() && OyuncuMesh && OyuncuMesh->GetSkeletalMeshAsset())
    {
        FMenuKarakterAyari& Varsayilan = MenuKarakterleri.AddDefaulted_GetRef();
        Varsayilan.KarakterAdi = FText::FromString(TEXT("Karakter"));
        Varsayilan.SkeletalMesh = OyuncuMesh->GetSkeletalMeshAsset();
        Varsayilan.AnimasyonSinifi = OyuncuMesh->GetAnimClass();
        Varsayilan.Rotasyon = OyuncuMesh->GetRelativeRotation();
        for (int32 MateryalIndex = 0; MateryalIndex < OyuncuMesh->GetNumMaterials(); ++MateryalIndex)
        {
            Varsayilan.Materyaller.Add(OyuncuMesh->GetMaterial(MateryalIndex));
        }
    }

    if (!KarakterGosterimNoktasi)
    {
        SetActorLocationAndRotation(Pawn->GetActorLocation(), Pawn->GetActorRotation());
    }

    const FVector VitrinHedefi = GetActorLocation() + FVector::UpVector * KarakterKameraBakisYuksekligi;
    const FVector UIKameraKonumu = GetActorLocation() + GetActorForwardVector() * KarakterKameraUzakligi
        + FVector::UpVector * KarakterKameraBakisYuksekligi;
    KarakterYakalamaKamerasi->SetWorldLocationAndRotation(UIKameraKonumu, (VitrinHedefi - UIKameraKonumu).Rotation());

    if (!MenuKamerasi)
    {
        for (TActorIterator<ACameraActor> It(GetWorld()); It; ++It)
        {
            if (It->ActorHasTag(TEXT("AnaMenuArkaPlanKamerasi")) || It->GetName().Contains(TEXT("AnaMenu_ArkaPlan_Kamerasi")))
            {
                MenuKamerasi = *It;
                break;
            }
        }
    }

    if (!MenuKamerasi)
    {
        const FVector VitrinKonumu = KarakterGosterimNoktasi ? KarakterGosterimNoktasi->GetActorLocation() : GetActorLocation();
        const FVector Hedef = VitrinKonumu + FVector::UpVector * KameraBakisYuksekligi;
        const FVector KameraKonumu = VitrinKonumu
            + Pawn->GetActorForwardVector() * OtomatikKameraMesafesi
            + FVector::UpVector * OtomatikKameraYuksekligi;
        FActorSpawnParameters Params;
        Params.Name = TEXT("OtomatikMenuKamerasi");
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        MenuKamerasi = GetWorld()->SpawnActor<ACameraActor>(KameraKonumu, (Hedef - KameraKonumu).Rotation(), Params);
    }

    if (MenuKamerasi && MenuKamerasi->GetCameraComponent())
    {
        MenuKamerasi->GetCameraComponent()->SetConstraintAspectRatio(false);
        MenuKamerasi->GetCameraComponent()->SetAspectRatio(9.0f / 16.0f);
    }

    if (UCameraComponent* OyuncuKamerasi = Pawn->FindComponentByClass<UCameraComponent>())
    {
        OyuncuKamerasi->ComponentTags.AddUnique(TEXT("Oyuncu_Takip_Kamerasi"));
    }
}

APlayerController* AAnaMenuYoneticisi::OyuncuKontrolcusunuGetir() const { return GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr; }

void AAnaMenuYoneticisi::MenuyuAc()
{
    APlayerController* PC = OyuncuKontrolcusunuGetir();
    if (!PC) return;
    if (APawn* Pawn = PC->GetPawn())
    {
        if (UKosucuModuBileseni* K = Pawn->FindComponentByClass<UKosucuModuBileseni>())
        {
            if (!bKosucuAyariSaklandi)
            {
                bKosucuOtomatikBaslatmaEskiDegeri = K->Ayarlar.bOtomatikBaslat;
                bKosucuAyariSaklandi = true;
            }
            K->Ayarlar.bOtomatikBaslat = false;
            K->KosuyuDurdur();
        }
        Pawn->SetActorHiddenInGame(true);
    }
    if (MenuKamerasi) PC->SetViewTarget(MenuKamerasi);
    VitrinKarakteri->SetVisibility(true, true);
    KarakterYakalamaKamerasi->SetVisibility(true);
    if (!MenuWidget && MenuWidgetSinifi)
    {
        MenuWidget = CreateWidget<UAnaMenuWidget>(PC, MenuWidgetSinifi);
        if (MenuWidget) { MenuWidget->YoneticiyiAyarla(this); MenuWidget->AddToViewport(100); }
    }
    PC->bShowMouseCursor = true;
    FInputModeUIOnly Mod; if (MenuWidget) Mod.SetWidgetToFocus(MenuWidget->TakeWidget()); PC->SetInputMode(Mod);
}

void AAnaMenuYoneticisi::OyunuBaslat()
{
    APlayerController* PC = OyuncuKontrolcusunuGetir();
    if (!PC || !PC->GetPawn()) return;
    GetWorldTimerManager().ClearTimer(AnimasyonZamanlayicisi);
    if (MenuKarakterleri.IsValidIndex(SeciliKarakter) && MenuKarakterleri[SeciliKarakter].BaslamaAnimasyonu)
        VitrinKarakteri->PlayAnimation(MenuKarakterleri[SeciliKarakter].BaslamaAnimasyonu, false);
    OyuncuyaSeciliKarakteriUygula();
    if (MenuWidget) { MenuWidget->RemoveFromParent(); MenuWidget = nullptr; }
    PC->bShowMouseCursor = false;
    PC->SetInputMode(FInputModeGameOnly());
    VitrinKarakteri->SetVisibility(false, true);
    KarakterYakalamaKamerasi->SetVisibility(false);

    float ToplamSure = FMath::Max(0.02f, KameraGecisSuresi);
    TActorIterator<AKosucuKameraYoneticisi> KameraIt(GetWorld());
    if (KameraIt)
    {
        ToplamSure = FMath::Max(0.05f, KameraIt->MenudenOyunaKameraGecisSuresi);
        KameraIt->KameraGecisiniBaslat(ToplamSure);
    }
    if (bGecisteKararmaKullan && PC->PlayerCameraManager)
    {
        const float YariSure = ToplamSure * 0.5f;
        PC->PlayerCameraManager->StartCameraFade(0.0f, 1.0f, YariSure, FLinearColor::Black, false, true);
        GetWorldTimerManager().SetTimer(KameraKesmeZamanlayicisi, this, &AAnaMenuYoneticisi::KamerayiOyuncuyaKes, YariSure, false);
    }
    else
    {
        PC->GetPawn()->SetActorHiddenInGame(false);
        PC->SetViewTargetWithBlend(PC->GetPawn(), ToplamSure, VTBlend_Cubic);
    }
    GetWorldTimerManager().SetTimer(OyunBaslatmaZamanlayicisi, this, &AAnaMenuYoneticisi::KosuyuGecisSonundaBaslat, ToplamSure, false);
}

void AAnaMenuYoneticisi::KamerayiOyuncuyaKes()
{
    APlayerController* PC = OyuncuKontrolcusunuGetir();
    if (!PC || !PC->GetPawn()) return;
    PC->GetPawn()->SetActorHiddenInGame(false);
    PC->SetViewTarget(PC->GetPawn());
    if (bGecisteKararmaKullan && PC->PlayerCameraManager)
    {
        PC->PlayerCameraManager->StartCameraFade(1.0f, 0.0f, FMath::Max(0.01f, KameraGecisSuresi * 0.5f), FLinearColor::Black, false, false);
    }
}

void AAnaMenuYoneticisi::KosuyuGecisSonundaBaslat()
{
    if (!bPlaySonrasiKosuyuBaslat) return;
    if (APlayerController* PC = OyuncuKontrolcusunuGetir()) if (APawn* P = PC->GetPawn())
        if (UKosucuModuBileseni* K = P->FindComponentByClass<UKosucuModuBileseni>())
        {
            // Menü boyunca kapalı tutulan otomatik başlangıç ayarını oyun için geri yükle.
            if (bKosucuAyariSaklandi) K->Ayarlar.bOtomatikBaslat = bKosucuOtomatikBaslatmaEskiDegeri;
            K->KosuyuBaslat();
        }
}

void AAnaMenuYoneticisi::SonrakiKarakter()
{
    if (MenuKarakterleri.IsEmpty()) return;
    for (int32 i=0; i<MenuKarakterleri.Num(); ++i) { SeciliKarakter=(SeciliKarakter+1)%MenuKarakterleri.Num(); if(MenuKarakterleri[SeciliKarakter].bKullanilabilir) break; }
    KarakteriUygula(true); if (MenuWidget) MenuWidget->KarakterYazisiniGuncelle();
}

void AAnaMenuYoneticisi::OncekiKarakter()
{
    if (MenuKarakterleri.IsEmpty()) return;
    for (int32 i=0; i<MenuKarakterleri.Num(); ++i) { SeciliKarakter=(SeciliKarakter-1+MenuKarakterleri.Num())%MenuKarakterleri.Num(); if(MenuKarakterleri[SeciliKarakter].bKullanilabilir) break; }
    KarakteriUygula(true); if (MenuWidget) MenuWidget->KarakterYazisiniGuncelle();
}

FText AAnaMenuYoneticisi::SeciliKarakterAdiniGetir() const
{
    return MenuKarakterleri.IsValidIndex(SeciliKarakter) ? MenuKarakterleri[SeciliKarakter].KarakterAdi : FText::FromString(TEXT("KARAKTER"));
}

void AAnaMenuYoneticisi::KarakteriUygula(bool bSecimAnimasyonu)
{
    if (!MenuKarakterleri.IsValidIndex(SeciliKarakter)) { VitrinKarakteri->SetVisibility(false); return; }
    const FMenuKarakterAyari& K = MenuKarakterleri[SeciliKarakter];
    VitrinKarakteri->SetVisibility(true); VitrinKarakteri->SetSkeletalMesh(K.SkeletalMesh);
    for (int32 MateryalIndex = 0; MateryalIndex < K.Materyaller.Num(); ++MateryalIndex)
    {
        if (K.Materyaller[MateryalIndex]) VitrinKarakteri->SetMaterial(MateryalIndex, K.Materyaller[MateryalIndex]);
    }
    const FTransform Temel = KarakterGosterimNoktasi ? KarakterGosterimNoktasi->GetActorTransform() : GetActorTransform();
    VitrinKarakteri->SetWorldLocation(Temel.TransformPosition(K.KonumOfseti));
    const FVector KamerayaYon = KarakterYakalamaKamerasi->GetComponentLocation() - VitrinKarakteri->GetComponentLocation();
    FRotator KamerayaBakis = KamerayaYon.Rotation();
    KamerayaBakis.Pitch = 0.0f; KamerayaBakis.Roll = 0.0f;
    VitrinKarakteri->SetWorldRotation(KamerayaBakis + K.Rotasyon); VitrinKarakteri->SetWorldScale3D(K.Olcek);
    UAnimSequenceBase* Oynat = bSecimAnimasyonu && K.SecilmeAnimasyonu ? K.SecilmeAnimasyonu : K.BeklemeAnimasyonu;
    if (Oynat) VitrinKarakteri->PlayAnimation(Oynat, !bSecimAnimasyonu);
    else if (K.AnimasyonSinifi) VitrinKarakteri->SetAnimInstanceClass(K.AnimasyonSinifi);
    GetWorldTimerManager().ClearTimer(AnimasyonZamanlayicisi);
    GetWorldTimerManager().SetTimer(AnimasyonZamanlayicisi, this, &AAnaMenuYoneticisi::RastgeleAnimasyonOynat,
        FMath::FRandRange(FMath::Max(1.f,MinEkAnimasyonAraligi), FMath::Max(MinEkAnimasyonAraligi,MaxEkAnimasyonAraligi)), false);
}

void AAnaMenuYoneticisi::RastgeleAnimasyonOynat()
{
    if (!MenuKarakterleri.IsValidIndex(SeciliKarakter)) return;
    const FMenuKarakterAyari& K=MenuKarakterleri[SeciliKarakter];
    if (!K.EkAnimasyonlar.IsEmpty()) if (UAnimSequenceBase* A=K.EkAnimasyonlar[FMath::RandRange(0,K.EkAnimasyonlar.Num()-1)])
    { VitrinKarakteri->PlayAnimation(A,false); GetWorldTimerManager().SetTimer(BeklemeyeDonmeZamanlayicisi,this,&AAnaMenuYoneticisi::BeklemeAnimasyonunaDon,FMath::Max(.1f,A->GetPlayLength()),false); return; }
    BeklemeAnimasyonunaDon();
}

void AAnaMenuYoneticisi::BeklemeAnimasyonunaDon() { KarakteriUygula(false); }

void AAnaMenuYoneticisi::OyuncuyaSeciliKarakteriUygula()
{
    if (!MenuKarakterleri.IsValidIndex(SeciliKarakter)) return;
    APlayerController* PC=OyuncuKontrolcusunuGetir(); APawn* P=PC?PC->GetPawn():nullptr; if(!P)return;
    USkeletalMeshComponent* M=P->FindComponentByClass<USkeletalMeshComponent>(); const FMenuKarakterAyari& K=MenuKarakterleri[SeciliKarakter];
    if(M && K.SkeletalMesh) { M->SetSkeletalMesh(K.SkeletalMesh); if(K.AnimasyonSinifi) M->SetAnimInstanceClass(K.AnimasyonSinifi); }
}
