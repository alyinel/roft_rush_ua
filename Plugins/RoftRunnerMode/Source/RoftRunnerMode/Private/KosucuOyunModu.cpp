#include "KosucuOyunModu.h"

#include "GameFramework/Pawn.h"
#include "UObject/ConstructorHelpers.h"

AKosucuOyunModu::AKosucuOyunModu()
{
    static ConstructorHelpers::FClassFinder<APawn> AnaKosucu(
        TEXT("/Game/Blueprints/SandboxCharacter_Mover"));

    if (AnaKosucu.Succeeded())
    {
        DefaultPawnClass = AnaKosucu.Class;
    }
}
