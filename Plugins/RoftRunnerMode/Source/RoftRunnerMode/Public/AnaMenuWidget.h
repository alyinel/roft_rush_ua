#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AnaMenuWidget.generated.h"

class AAnaMenuYoneticisi;
class STextBlock;
class UMaterialInstanceDynamic;
struct FSlateBrush;

UCLASS(BlueprintType, Blueprintable, meta=(DisplayName="Ana Menü Widget'ı"))
class ROFTRUNNERMODE_API UAnaMenuWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    void YoneticiyiAyarla(AAnaMenuYoneticisi* YeniYonetici);
    void KarakterYazisiniGuncelle();

protected:
    virtual TSharedRef<SWidget> RebuildWidget() override;
    virtual void NativeConstruct() override;

private:
    FReply OynaTiklandi();
    FReply SolTiklandi();
    FReply SagTiklandi();
    UFUNCTION() void BlueprintOynaTiklandi();
    UFUNCTION() void BlueprintSolTiklandi();
    UFUNCTION() void BlueprintSagTiklandi();
    TWeakObjectPtr<AAnaMenuYoneticisi> Yonetici;
    TSharedPtr<STextBlock> KarakterYazisi;
    TSharedPtr<FSlateBrush> KarakterFircası;
    UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> KarakterKompozitMateryali;
};
