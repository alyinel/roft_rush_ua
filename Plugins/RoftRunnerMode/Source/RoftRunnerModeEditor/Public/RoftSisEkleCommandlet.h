#pragma once

#include "Commandlets/Commandlet.h"
#include "RoftSisEkleCommandlet.generated.h"

UCLASS()
class ROFTRUNNERMODEEDITOR_API URoftSisEkleCommandlet : public UCommandlet
{
    GENERATED_BODY()
public:
    URoftSisEkleCommandlet();
    virtual int32 Main(const FString& Params) override;
};
