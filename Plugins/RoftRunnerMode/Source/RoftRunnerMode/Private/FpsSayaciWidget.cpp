#include "FpsSayaciWidget.h"

#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Text/STextBlock.h"

TSharedRef<SWidget> UFpsSayaciWidget::RebuildWidget()
{
    return SNew(SOverlay)
        + SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Top).Padding(16.0f, 56.0f, 16.0f, 0.0f)
        [
            SNew(SBorder)
            .Padding(FMargin(10.0f, 5.0f))
            .BorderBackgroundColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.62f))
            [
                SAssignNew(FpsMetni, STextBlock)
                .Text(FText::FromString(TEXT("FPS: --")))
                .Font(FCoreStyle::GetDefaultFontStyle(TEXT("Bold"), 22))
                .ColorAndOpacity(FLinearColor(0.1f, 1.0f, 0.2f, 1.0f))
            ]
        ];
}

void UFpsSayaciWidget::FpsGuncelle(float DeltaTime)
{
    BirikenSure += DeltaTime;
    ++KareSayisi;
    if (BirikenSure < 0.35f || !FpsMetni.IsValid()) return;
    const int32 Fps = FMath::RoundToInt(KareSayisi / FMath::Max(BirikenSure, 0.001f));
    FpsMetni->SetText(FText::FromString(FString::Printf(TEXT("FPS: %d"), Fps)));
    BirikenSure = 0.0f;
    KareSayisi = 0;
}
