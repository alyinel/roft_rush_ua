#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "KosucuModuTipleri.h"
#include "KosucuModuProjeAyarlari.generated.h"

UCLASS(Config=Game, DefaultConfig, meta=(DisplayName="Koşucu Modu"))
class ROFTRUNNERMODE_API UKosucuModuProjeAyarlari : public UDeveloperSettings
{
    GENERATED_BODY()

public:
    UKosucuModuProjeAyarlari();

    UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="Koşucu Modu", meta=(DisplayName="Varsayılan Koşucu Ayarları", ShowOnlyInnerProperties))
    FKosucuModuAyarlari Ayarlar;

    virtual FName GetCategoryName() const override;
#if WITH_EDITOR
    virtual FText GetSectionText() const override;
#endif
};
