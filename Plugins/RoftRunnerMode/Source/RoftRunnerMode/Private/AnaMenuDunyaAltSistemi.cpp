#include "AnaMenuDunyaAltSistemi.h"

#include "AnaMenuYoneticisi.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "KosucuKameraYoneticisi.h"
#include "FpsSayaciWidget.h"
#include "HAL/IConsoleManager.h"
#include "HAL/PlatformFramePacer.h"

#if PLATFORM_ANDROID
#include "Android/AndroidPlatformMisc.h"
#endif

bool UAnaMenuDunyaAltSistemi::ShouldCreateSubsystem(UObject* Outer) const
{
    const UWorld* World = Cast<UWorld>(Outer);
    return World && (World->WorldType == EWorldType::Game || World->WorldType == EWorldType::PIE);
}

void UAnaMenuDunyaAltSistemi::Tick(float DeltaTime)
{
    if (!GetWorld()) return;
    APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->GetPawn()) return;

    if (!bFpsSiniriUygulandi)
    {
        CihazFpsSiniriniUygula();
        bFpsSiniriUygulandi = true;
    }

    if (!FpsSayaci)
    {
        FpsSayaci = CreateWidget<UFpsSayaciWidget>(PC, UFpsSayaciWidget::StaticClass());
        if (FpsSayaci) FpsSayaci->AddToViewport(10000);
    }
    if (FpsSayaci) FpsSayaci->FpsGuncelle(DeltaTime);

    if (bMenuOlusturuldu) return;

    TActorIterator<AKosucuKameraYoneticisi> KameraIt(GetWorld());
    const bool bKameraYoneticisiVar = static_cast<bool>(KameraIt);
    if (!bKameraYoneticisiVar)
    {
        FActorSpawnParameters KameraParams;
        KameraParams.Name = TEXT("Kosucu_Kamera_Yoneticisi_Runtime");
        KameraParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        GetWorld()->SpawnActor<AKosucuKameraYoneticisi>(AKosucuKameraYoneticisi::StaticClass(), FTransform::Identity, KameraParams);
    }

    TActorIterator<AAnaMenuYoneticisi> MenuIt(GetWorld());
    if (MenuIt)
    {
        bMenuOlusturuldu = true;
        return;
    }

    FActorSpawnParameters Params;
    Params.Name = TEXT("OtomatikAnaMenuYoneticisi");
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    GetWorld()->SpawnActor<AAnaMenuYoneticisi>(AAnaMenuYoneticisi::StaticClass(), FTransform::Identity, Params);
    bMenuOlusturuldu = true;
}

void UAnaMenuDunyaAltSistemi::CihazFpsSiniriniUygula()
{
    IConsoleManager& Konsol = IConsoleManager::Get();
    if (IConsoleVariable* Deger = Konsol.FindConsoleVariable(TEXT("t.MaxFPS")))
    {
        Deger->Set(0.0f, ECVF_SetByGameSetting);
    }
    if (IConsoleVariable* Deger = Konsol.FindConsoleVariable(TEXT("r.VSync")))
    {
        Deger->Set(0, ECVF_SetByGameSetting);
    }
    if (IConsoleVariable* Deger = Konsol.FindConsoleVariable(TEXT("a.UseSwappyForFramePacing")))
    {
        Deger->Set(1, ECVF_SetByGameSetting);
    }
    if (IConsoleVariable* Deger = Konsol.FindConsoleVariable(TEXT("a.SupportNonVSyncMultipleFrameRates")))
    {
        Deger->Set(1, ECVF_SetByGameSetting);
    }

#if PLATFORM_ANDROID
    const TArray<int32> DesteklenenHizlar = FAndroidMisc::GetSupportedNativeDisplayRefreshRates();
    int32 EnYuksekHiz = 0;
    for (const int32 Hiz : DesteklenenHizlar)
    {
        EnYuksekHiz = FMath::Max(EnYuksekHiz, Hiz);
    }

    if (EnYuksekHiz > 0)
    {
        FPlatformRHIFramePacer::SetFramePace(EnYuksekHiz);
        UE_LOG(LogTemp, Display, TEXT("Android FPS hedefi cihaz ekranina gore %d olarak ayarlandi."), EnYuksekHiz);
    }
    else
    {
        FPlatformRHIFramePacer::SetFramePace(0);
        UE_LOG(LogTemp, Warning, TEXT("Android ekran yenileme hizi okunamadi; FPS siniri kaldirildi."));
    }
#else
    FPlatformRHIFramePacer::SetFramePace(0);
#endif
}

TStatId UAnaMenuDunyaAltSistemi::GetStatId() const
{
    RETURN_QUICK_DECLARE_CYCLE_STAT(UAnaMenuDunyaAltSistemi, STATGROUP_Tickables);
}
