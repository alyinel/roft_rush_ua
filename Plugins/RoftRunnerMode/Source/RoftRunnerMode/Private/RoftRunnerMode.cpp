#include "RoftRunnerMode.h"

#include "Modules/ModuleManager.h"

#if WITH_EDITOR
#include "Camera/CameraActor.h"
#include "Editor.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Materials/Material.h"
#include "Materials/MaterialExpressionOneMinus.h"
#include "Materials/MaterialExpressionTextureSampleParameter2D.h"
#include "Misc/PackageName.h"
#include "UObject/SavePackage.h"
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
    if (!GEditor || IsRunningGame()) return true;
    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World || World->WorldType != EWorldType::Editor || !World->GetOutermost()->GetName().Contains(TEXT("DefaultLevel"))) return true;
    for (TActorIterator<ACameraActor> It(World); It; ++It)
    {
        if (It->ActorHasTag(TEXT("AnaMenuArkaPlanKamerasi")) || It->GetActorLabel() == TEXT("AnaMenu_ArkaPlan_Kamerasi")) return true;
    }
    FActorSpawnParameters Params;
    Params.Name = TEXT("AnaMenu_ArkaPlan_Kamerasi");
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    if (ACameraActor* Kamera = World->SpawnActor<ACameraActor>(FVector(0.0f, 0.0f, 200.0f), FRotator::ZeroRotator, Params))
    {
        Kamera->SetActorLabel(TEXT("AnaMenu_ArkaPlan_Kamerasi"));
        Kamera->Tags.AddUnique(TEXT("AnaMenuArkaPlanKamerasi"));
        Kamera->GetOutermost()->MarkPackageDirty();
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
#endif
