#include "RoftRunnerMode.h"

#include "Modules/ModuleManager.h"

#if WITH_EDITOR
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Editor.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Materials/Material.h"
#include "Materials/MaterialExpressionOneMinus.h"
#include "Materials/MaterialExpressionTextureSampleParameter2D.h"
#include "Misc/PackageName.h"
#include "UObject/SavePackage.h"
#include "AnaMenuWidget.h"
#include "Blueprint/WidgetBlueprintGeneratedClass.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "WidgetBlueprint.h"
#include "KosucuKameraYoneticisi.h"
#endif

IMPLEMENT_MODULE(FRoftRunnerModeModule, RoftRunnerMode)

void FRoftRunnerModeModule::StartupModule()
{
#if WITH_EDITOR
    EditorTickerHandle = FTSTicker::GetCoreTicker().AddTicker(
        FTickerDelegate::CreateRaw(this, &FRoftRunnerModeModule::EditorKamerasiniDogrula), 1.0f);
#endif
}

void FRoftRunnerModeModule::ShutdownModule()
{
#if WITH_EDITOR
    if (EditorTickerHandle.IsValid()) FTSTicker::GetCoreTicker().RemoveTicker(EditorTickerHandle);
#endif
}

#if WITH_EDITOR
bool FRoftRunnerModeModule::EditorKamerasiniDogrula(float DeltaTime)
{
    EditorKarakterMateryaliniDogrula();
    EditorAnaMenuWidgetiniDogrula();
    if (!GEditor || IsRunningGame()) return true;
    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World || World->WorldType != EWorldType::Editor || !World->GetOutermost()->GetName().Contains(TEXT("DefaultLevel"))) return true;
    bool bMenuKamerasiVar = false;
    for (TActorIterator<ACameraActor> It(World); It; ++It)
    {
        if (It->ActorHasTag(TEXT("AnaMenuArkaPlanKamerasi")) || It->GetActorLabel() == TEXT("AnaMenu_ArkaPlan_Kamerasi"))
        {
            if (UCameraComponent* KameraBileseni = It->GetCameraComponent())
            {
                KameraBileseni->SetConstraintAspectRatio(false);
                KameraBileseni->SetAspectRatio(9.0f / 16.0f);
            }
            bMenuKamerasiVar = true;
            break;
        }
    }
    if (!bMenuKamerasiVar)
    {
        FActorSpawnParameters Params;
        Params.Name = TEXT("AnaMenu_ArkaPlan_Kamerasi");
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        if (ACameraActor* Kamera = World->SpawnActor<ACameraActor>(FVector(0.0f, 0.0f, 200.0f), FRotator::ZeroRotator, Params))
        {
            Kamera->SetActorLabel(TEXT("AnaMenu_ArkaPlan_Kamerasi"));
            Kamera->Tags.AddUnique(TEXT("AnaMenuArkaPlanKamerasi"));
            Kamera->GetCameraComponent()->SetConstraintAspectRatio(false);
            Kamera->GetCameraComponent()->SetAspectRatio(9.0f / 16.0f);
            Kamera->GetOutermost()->MarkPackageDirty();
        }
    }

    bool bKameraYoneticisiVar = false;
    for (TActorIterator<AKosucuKameraYoneticisi> It(World); It; ++It) { bKameraYoneticisiVar = true; break; }
    if (!bKameraYoneticisiVar)
    {
        FActorSpawnParameters Params;
        Params.Name = TEXT("Kosucu_Kamera_Yoneticisi");
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        if (AKosucuKameraYoneticisi* Yonetici = World->SpawnActor<AKosucuKameraYoneticisi>(FVector::ZeroVector, FRotator::ZeroRotator, Params))
        {
            Yonetici->SetActorLabel(TEXT("Kosucu_Kamera_Yoneticisi"));
            Yonetici->GetOutermost()->MarkPackageDirty();
        }
    }

    return true;
}

void FRoftRunnerModeModule::EditorKarakterMateryaliniDogrula()
{
    static bool bKontrolEdildi = false;
    if (bKontrolEdildi) return;
    bKontrolEdildi = true;
    const TCHAR* NesneYolu = TEXT("/Game/UI/M_MenuKarakterKompozit.M_MenuKarakterKompozit");
    if (LoadObject<UMaterial>(nullptr, NesneYolu)) return;

    const FString PaketAdi = TEXT("/Game/UI/M_MenuKarakterKompozit");
    UPackage* Paket = CreatePackage(*PaketAdi);
    UMaterial* Materyal = NewObject<UMaterial>(Paket, TEXT("M_MenuKarakterKompozit"), RF_Public | RF_Standalone);
    Materyal->MaterialDomain = MD_UI;
    Materyal->BlendMode = BLEND_Translucent;

    UMaterialExpressionTextureSampleParameter2D* Ornek = NewObject<UMaterialExpressionTextureSampleParameter2D>(Materyal);
    Ornek->ParameterName = TEXT("MenuKarakterTexture");
    UMaterialExpressionOneMinus* TersAlfa = NewObject<UMaterialExpressionOneMinus>(Materyal);
    TersAlfa->Input.Expression = Ornek;
    TersAlfa->Input.OutputIndex = 4;
    Materyal->GetExpressionCollection().AddExpression(Ornek);
    Materyal->GetExpressionCollection().AddExpression(TersAlfa);
    UMaterialEditorOnlyData* Veri = Materyal->GetEditorOnlyData();
    Veri->EmissiveColor.Expression = Ornek;
    Veri->Opacity.Expression = TersAlfa;
    Materyal->PostEditChange();
    FAssetRegistryModule::AssetCreated(Materyal);
    Paket->MarkPackageDirty();
    const FString Dosya = FPackageName::LongPackageNameToFilename(PaketAdi, FPackageName::GetAssetPackageExtension());
    FSavePackageArgs Kayit;
    Kayit.TopLevelFlags = RF_Public | RF_Standalone;
    UPackage::SavePackage(Paket, Materyal, *Dosya, Kayit);
}

void FRoftRunnerModeModule::EditorAnaMenuWidgetiniDogrula()
{
    static bool bWidgetKontrolEdildi = false;
    if (bWidgetKontrolEdildi) return;
    bWidgetKontrolEdildi = true;
    if (LoadObject<UWidgetBlueprint>(nullptr, TEXT("/Game/UI/WBP_AnaMenu.WBP_AnaMenu"))) return;

    const FString PaketAdi = TEXT("/Game/UI/WBP_AnaMenu");
    UPackage* Paket = CreatePackage(*PaketAdi);
    UWidgetBlueprint* BP = Cast<UWidgetBlueprint>(FKismetEditorUtilities::CreateBlueprint(
        UAnaMenuWidget::StaticClass(), Paket, TEXT("WBP_AnaMenu"), BPTYPE_Normal,
        UWidgetBlueprint::StaticClass(), UWidgetBlueprintGeneratedClass::StaticClass(), TEXT("RoftRunnerMode")));
    if (!BP || !BP->WidgetTree) return;

    UCanvasPanel* KokPanel = BP->WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("ROOT_AnaMenu"));
    BP->WidgetTree->RootWidget = KokPanel;
    auto Yerlestir = [KokPanel](UWidget* Widget, const FAnchors& Anchor, const FVector2D& Konum, const FVector2D& Boyut, const FVector2D& Hizalama)
    {
        UCanvasPanelSlot* Slot = KokPanel->AddChildToCanvas(Widget);
        Slot->SetAnchors(Anchor); Slot->SetPosition(Konum); Slot->SetSize(Boyut); Slot->SetAlignment(Hizalama);
        return Slot;
    };
    auto MetinButonu = [BP](FName Ad, const TCHAR* Yazi, int32 Boyut)
    {
        UButton* Buton = BP->WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), Ad);
        UTextBlock* Metin = BP->WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), *FString::Printf(TEXT("TXT_%s"), *Ad.ToString()));
        Metin->SetText(FText::FromString(Yazi)); Metin->SetJustification(ETextJustify::Center);
        FSlateFontInfo Font = Metin->GetFont(); Font.Size = Boyut; Metin->SetFont(Font);
        Buton->AddChild(Metin); return Buton;
    };

    UImage* Karakter = BP->WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("IMG_MenuKarakteri"));
    Yerlestir(Karakter, FAnchors(.5f,.5f), FVector2D(0,-30), FVector2D(620,720), FVector2D(.5f,.5f));
    UImage* Logo = BP->WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("IMG_Logo"));
    Yerlestir(Logo, FAnchors(.5f,0.f), FVector2D(0,110), FVector2D(420,210), FVector2D(.5f,0.f));

    UButton* Sol = MetinButonu(TEXT("BTN_SolKarakter"), TEXT("<"), 38);
    Yerlestir(Sol, FAnchors(.5f,.5f), FVector2D(-245,245), FVector2D(70,70), FVector2D(.5f,.5f));
    UButton* Sag = MetinButonu(TEXT("BTN_SagKarakter"), TEXT(">"), 38);
    Yerlestir(Sag, FAnchors(.5f,.5f), FVector2D(245,245), FVector2D(70,70), FVector2D(.5f,.5f));
    UTextBlock* KarakterAdi = BP->WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TXT_KarakterAdi"));
    KarakterAdi->SetText(FText::FromString(TEXT("Karakter"))); KarakterAdi->SetJustification(ETextJustify::Center);
    Yerlestir(KarakterAdi, FAnchors(.5f,.5f), FVector2D(0,245), FVector2D(380,60), FVector2D(.5f,.5f));
    UButton* Oyna = MetinButonu(TEXT("BTN_Oyna"), TEXT("OYNA"), 42);
    Oyna->SetBackgroundColor(FLinearColor(1.f,.45f,.02f,1.f));
    Yerlestir(Oyna, FAnchors(.5f,1.f), FVector2D(0,-145), FVector2D(360,95), FVector2D(.5f,1.f));

    const TCHAR* SolYazilar[] = {TEXT("REKOR"),TEXT("GÖREV"),TEXT("TAKVİM"),TEXT("ETKİNLİK")};
    const TCHAR* SolAdlar[] = {TEXT("BTN_Rekor"),TEXT("BTN_Gorev"),TEXT("BTN_Takvim"),TEXT("BTN_Etkinlik")};
    for (int32 i=0;i<4;++i) Yerlestir(MetinButonu(SolAdlar[i],SolYazilar[i],14),FAnchors(0.f,.5f),FVector2D(28,-230+i*105),FVector2D(100,82),FVector2D(0.f,.5f));
    const TCHAR* SagYazilar[] = {TEXT("ÖDÜL"),TEXT("KUTU"),TEXT("TAKIM"),TEXT("BONUS")};
    const TCHAR* SagAdlar[] = {TEXT("BTN_Odul"),TEXT("BTN_Kutu"),TEXT("BTN_Takim"),TEXT("BTN_Bonus")};
    for (int32 i=0;i<4;++i) Yerlestir(MetinButonu(SagAdlar[i],SagYazilar[i],14),FAnchors(1.f,.5f),FVector2D(-28,-230+i*105),FVector2D(100,82),FVector2D(1.f,.5f));
    const TCHAR* AltYazilar[] = {TEXT("GÖREVLER"),TEXT("KARAKTER"),TEXT("MAĞAZA"),TEXT("ETKİNLİKLER")};
    const TCHAR* AltAdlar[] = {TEXT("BTN_AltGorev"),TEXT("BTN_AltKarakter"),TEXT("BTN_AltMagaza"),TEXT("BTN_AltEtkinlik")};
    for (int32 i=0;i<4;++i)
    {
        const float X=(i+.5f)/4.f;
        Yerlestir(MetinButonu(AltAdlar[i],AltYazilar[i],15),FAnchors(X,1.f),FVector2D(0,-20),FVector2D(230,78),FVector2D(.5f,1.f));
    }

    FKismetEditorUtilities::CompileBlueprint(BP);
    FAssetRegistryModule::AssetCreated(BP); Paket->MarkPackageDirty();
    const FString Dosya = FPackageName::LongPackageNameToFilename(PaketAdi, FPackageName::GetAssetPackageExtension());
    FSavePackageArgs Kayit; Kayit.TopLevelFlags = RF_Public | RF_Standalone;
    UPackage::SavePackage(Paket, BP, *Dosya, Kayit);
}
#endif
