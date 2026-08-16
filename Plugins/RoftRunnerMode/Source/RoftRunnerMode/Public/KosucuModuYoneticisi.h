#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KosucuModuTipleri.h"
#include "KosucuModuYoneticisi.generated.h"

UCLASS(BlueprintType, Blueprintable, meta=(DisplayName="Koşucu Modu Yöneticisi"))
class ROFTRUNNERMODE_API AKosucuModuYoneticisi : public AActor
{
    GENERATED_BODY()

public:
    AKosucuModuYoneticisi();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Koşucu Modu", meta=(DisplayName="Bu Yöneticiyi Kullan"))
    bool bBuYoneticiyiKullan = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Koşucu Modu", meta=(DisplayName="Koşucu Modu Ayarları", ShowOnlyInnerProperties))
    FKosucuModuAyarlari Ayarlar;
};
