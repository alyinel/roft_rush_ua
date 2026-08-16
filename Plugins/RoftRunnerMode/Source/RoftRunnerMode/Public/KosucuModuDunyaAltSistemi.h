#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "KosucuModuDunyaAltSistemi.generated.h"

class UKosucuModuBileseni;

UCLASS(meta=(DisplayName="Koşucu Modu Dünya Alt Sistemi"))
class ROFTRUNNERMODE_API UKosucuModuDunyaAltSistemi : public UTickableWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
    virtual void Tick(float DeltaTime) override;
    virtual TStatId GetStatId() const override;
    virtual bool IsTickableWhenPaused() const override { return false; }

private:
    void OyuncuyaKosucuBileseniEkle();
    TWeakObjectPtr<UKosucuModuBileseni> KosucuBileseni;
};
