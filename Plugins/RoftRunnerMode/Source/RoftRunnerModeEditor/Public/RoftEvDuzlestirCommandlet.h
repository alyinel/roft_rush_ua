#pragma once

#include "Commandlets/Commandlet.h"
#include "RoftEvDuzlestirCommandlet.generated.h"

UCLASS()
class ROFTRUNNERMODEEDITOR_API URoftEvDuzlestirCommandlet : public UCommandlet
{
    GENERATED_BODY()

public:
    URoftEvDuzlestirCommandlet();
    virtual int32 Main(const FString& Params) override;
};
