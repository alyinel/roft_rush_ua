#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "KosucuOyunModu.generated.h"

UCLASS(meta=(DisplayName="Koşucu Oyun Modu"))
class ROFTRUNNERMODE_API AKosucuOyunModu : public AGameModeBase
{
    GENERATED_BODY()

public:
    AKosucuOyunModu();
};
