#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Tickable.h"
#include "AnaMenuDunyaAltSistemi.generated.h"

class UFpsSayaciWidget;

UCLASS()
class ROFTRUNNERMODE_API UAnaMenuDunyaAltSistemi : public UTickableWorldSubsystem
{
    GENERATED_BODY()
public:
    virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
    virtual void Tick(float DeltaTime) override;
    virtual TStatId GetStatId() const override;
private:
    void CihazFpsSiniriniUygula();

    bool bMenuOlusturuldu = false;
    bool bFpsSiniriUygulandi = false;
    UPROPERTY(Transient)
    TObjectPtr<UFpsSayaciWidget> FpsSayaci = nullptr;
};
