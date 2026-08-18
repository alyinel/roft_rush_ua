#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FpsSayaciWidget.generated.h"

class STextBlock;

UCLASS(meta=(DisplayName="FPS Sayacı"))
class ROFTRUNNERMODE_API UFpsSayaciWidget : public UUserWidget
{
    GENERATED_BODY()
public:
    void FpsGuncelle(float DeltaTime);
protected:
    virtual TSharedRef<SWidget> RebuildWidget() override;
private:
    TSharedPtr<STextBlock> FpsMetni;
    float BirikenSure = 0.0f;
    int32 KareSayisi = 0;
};
