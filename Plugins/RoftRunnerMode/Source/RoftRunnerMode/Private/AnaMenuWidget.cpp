#include "AnaMenuWidget.h"

#include "AnaMenuYoneticisi.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SUniformGridPanel.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Images/SImage.h"
#include "Styling/SlateBrush.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UAnaMenuWidget::YoneticiyiAyarla(AAnaMenuYoneticisi* YeniYonetici) { Yonetici = YeniYonetici; KarakterYazisiniGuncelle(); }

TSharedRef<SWidget> UAnaMenuWidget::RebuildWidget()
{
    if (WidgetTree && WidgetTree->RootWidget)
    {
        return Super::RebuildWidget();
    }
    const FAnaMenuGorselAyarlari* G = Yonetici.IsValid() ? &Yonetici->GorselAyarlar : nullptr;
    const FLinearColor Vurgu = G ? G->VurguRengi : FLinearColor(1.f, .48f, .03f, 1.f);
    const FLinearColor Panel = G ? G->PanelRengi : FLinearColor(.02f, .08f, .16f, .82f);
    const FLinearColor Yazi = G ? G->YaziRengi : FLinearColor::White;
    const FText Oyna = G ? G->OynaYazisi : FText::FromString(TEXT("OYNA"));
    const FText Karakterler = G ? G->KarakterlerYazisi : FText::FromString(TEXT("KARAKTERLER"));
    const FText Magaza = G ? G->MagazaYazisi : FText::FromString(TEXT("MAĞAZA"));
    const FText Gorevler = G ? G->GorevlerYazisi : FText::FromString(TEXT("GÖREVLER"));

    TSharedRef<SOverlay> Katman = SNew(SOverlay);
    KarakterFircası = MakeShared<FSlateBrush>();
    if (Yonetici.IsValid() && Yonetici->KarakterRenderTargetiniGetir())
    {
        if (UMaterialInterface* Temel = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/UI/M_MenuKarakterKompozit.M_MenuKarakterKompozit")))
        {
            KarakterKompozitMateryali = UMaterialInstanceDynamic::Create(Temel, this);
            KarakterKompozitMateryali->SetTextureParameterValue(TEXT("MenuKarakterTexture"), Yonetici->KarakterRenderTargetiniGetir());
            KarakterFircası->SetResourceObject(KarakterKompozitMateryali);
        }
        else
        {
            KarakterFircası->SetResourceObject(Yonetici->KarakterRenderTargetiniGetir());
        }
        KarakterFircası->ImageSize = FVector2D(700.0f, 700.0f);
        KarakterFircası->DrawAs = ESlateBrushDrawType::Image;
    }
    Katman->AddSlot().HAlign(HAlign_Center).VAlign(VAlign_Center).Padding(0.f, 0.f, 0.f, 70.f)
    [
        SNew(SBox).WidthOverride(700.f).HeightOverride(700.f)
        [SNew(SImage).Image(KarakterFircası.Get())]
    ];
    Katman->AddSlot().HAlign(HAlign_Center).VAlign(VAlign_Bottom).Padding(24.f, 24.f, 24.f, 105.f)
    [
        SNew(SVerticalBox)
        + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 12)
        [
            SNew(SHorizontalBox)
            + SHorizontalBox::Slot().AutoWidth()[SNew(SButton).OnClicked_UObject(this, &UAnaMenuWidget::SolTiklandi).Content()[SNew(STextBlock).Text(FText::FromString(TEXT("<"))).Font(FCoreStyle::GetDefaultFontStyle("Bold", 36)).ColorAndOpacity(Yazi)]]
            + SHorizontalBox::Slot().AutoWidth().Padding(25, 8)[SAssignNew(KarakterYazisi, STextBlock).Text(FText::FromString(TEXT("KARAKTER"))).Font(FCoreStyle::GetDefaultFontStyle("Bold", 24)).ColorAndOpacity(Yazi)]
            + SHorizontalBox::Slot().AutoWidth()[SNew(SButton).OnClicked_UObject(this, &UAnaMenuWidget::SagTiklandi).Content()[SNew(STextBlock).Text(FText::FromString(TEXT(">"))).Font(FCoreStyle::GetDefaultFontStyle("Bold", 36)).ColorAndOpacity(Yazi)]]
        ]
        + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
        [
            SNew(SBox).WidthOverride(330.f).HeightOverride(82.f)
            [SNew(SButton).ButtonColorAndOpacity(Vurgu).OnClicked_UObject(this, &UAnaMenuWidget::OynaTiklandi).Content()[SNew(STextBlock).Text(Oyna).Justification(ETextJustify::Center).Font(FCoreStyle::GetDefaultFontStyle("Bold", 36)).ColorAndOpacity(Yazi)]]
        ]
    ];
    Katman->AddSlot().HAlign(HAlign_Fill).VAlign(VAlign_Bottom)
    [
        SNew(SBorder).BorderBackgroundColor(Panel).Padding(8)
        [
            SNew(SUniformGridPanel).SlotPadding(FMargin(8, 4))
            + SUniformGridPanel::Slot(0,0)[SNew(SButton).Content()[SNew(STextBlock).Text(Gorevler).Justification(ETextJustify::Center).ColorAndOpacity(Yazi)]]
            + SUniformGridPanel::Slot(1,0)[SNew(SButton).Content()[SNew(STextBlock).Text(Karakterler).Justification(ETextJustify::Center).ColorAndOpacity(Yazi)]]
            + SUniformGridPanel::Slot(2,0)[SNew(SButton).Content()[SNew(STextBlock).Text(Magaza).Justification(ETextJustify::Center).ColorAndOpacity(Yazi)]]
        ]
    ];
    KarakterYazisiniGuncelle();
    return Katman;
}

void UAnaMenuWidget::NativeConstruct()
{
    Super::NativeConstruct();
    if (!WidgetTree) return;
    if (UButton* B = Cast<UButton>(WidgetTree->FindWidget(TEXT("BTN_Oyna")))) B->OnClicked.AddUniqueDynamic(this, &UAnaMenuWidget::BlueprintOynaTiklandi);
    if (UButton* B = Cast<UButton>(WidgetTree->FindWidget(TEXT("BTN_SolKarakter")))) B->OnClicked.AddUniqueDynamic(this, &UAnaMenuWidget::BlueprintSolTiklandi);
    if (UButton* B = Cast<UButton>(WidgetTree->FindWidget(TEXT("BTN_SagKarakter")))) B->OnClicked.AddUniqueDynamic(this, &UAnaMenuWidget::BlueprintSagTiklandi);
    if (UImage* I = Cast<UImage>(WidgetTree->FindWidget(TEXT("IMG_MenuKarakteri"))))
    {
        if (Yonetici.IsValid() && Yonetici->KarakterRenderTargetiniGetir())
        {
            if (UMaterialInterface* Temel = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/UI/M_MenuKarakterKompozit.M_MenuKarakterKompozit")))
            {
                KarakterKompozitMateryali = UMaterialInstanceDynamic::Create(Temel, this);
                KarakterKompozitMateryali->SetTextureParameterValue(TEXT("MenuKarakterTexture"), Yonetici->KarakterRenderTargetiniGetir());
                I->SetBrushFromMaterial(KarakterKompozitMateryali);
            }
        }
    }
    KarakterYazisiniGuncelle();
}

void UAnaMenuWidget::KarakterYazisiniGuncelle()
{
    if (!Yonetici.IsValid()) return;
    if (KarakterYazisi.IsValid()) KarakterYazisi->SetText(Yonetici->SeciliKarakterAdiniGetir());
    if (WidgetTree) if (UTextBlock* T = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("TXT_KarakterAdi")))) T->SetText(Yonetici->SeciliKarakterAdiniGetir());
}
FReply UAnaMenuWidget::OynaTiklandi() { if (Yonetici.IsValid()) Yonetici->OyunuBaslat(); return FReply::Handled(); }
FReply UAnaMenuWidget::SolTiklandi() { if (Yonetici.IsValid()) Yonetici->OncekiKarakter(); return FReply::Handled(); }
FReply UAnaMenuWidget::SagTiklandi() { if (Yonetici.IsValid()) Yonetici->SonrakiKarakter(); return FReply::Handled(); }
void UAnaMenuWidget::BlueprintOynaTiklandi() { if (Yonetici.IsValid()) Yonetici->OyunuBaslat(); }
void UAnaMenuWidget::BlueprintSolTiklandi() { if (Yonetici.IsValid()) Yonetici->OncekiKarakter(); }
void UAnaMenuWidget::BlueprintSagTiklandi() { if (Yonetici.IsValid()) Yonetici->SonrakiKarakter(); }

