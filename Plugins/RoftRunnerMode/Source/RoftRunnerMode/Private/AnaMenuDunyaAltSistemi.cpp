#include "AnaMenuDunyaAltSistemi.h"

#include "AnaMenuYoneticisi.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"

bool UAnaMenuDunyaAltSistemi::ShouldCreateSubsystem(UObject* Outer) const
{
    const UWorld* World = Cast<UWorld>(Outer);
    return World && (World->WorldType == EWorldType::Game || World->WorldType == EWorldType::PIE);
}

void UAnaMenuDunyaAltSistemi::Tick(float DeltaTime)
{
    if (bMenuOlusturuldu || !GetWorld()) return;
    APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->GetPawn()) return;

    for (TActorIterator<AAnaMenuYoneticisi> It(GetWorld()); It; ++It)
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

TStatId UAnaMenuDunyaAltSistemi::GetStatId() const
{
    RETURN_QUICK_DECLARE_CYCLE_STAT(UAnaMenuDunyaAltSistemi, STATGROUP_Tickables);
}
