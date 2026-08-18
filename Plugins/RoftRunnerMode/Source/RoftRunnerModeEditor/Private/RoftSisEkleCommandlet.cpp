#include "RoftSisEkleCommandlet.h"

#include "Editor.h"
#include "EngineUtils.h"
#include "FileHelpers.h"
#include "Misc/PackageName.h"
#include "MobilSisYoneticisi.h"

URoftSisEkleCommandlet::URoftSisEkleCommandlet()
{
    IsClient = false;
    IsServer = false;
    IsEditor = true;
    LogToConsole = true;
}

int32 URoftSisEkleCommandlet::Main(const FString& Params)
{
    const FString MapPackage = TEXT("/Game/Levels/DefaultLevel");
    const FString MapFilename = FPackageName::LongPackageNameToFilename(MapPackage, FPackageName::GetMapPackageExtension());
    if (!FEditorFileUtils::LoadMap(MapFilename, false, false)) return 1;
    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World || !World->PersistentLevel) return 2;

    bool bEtkin = true;
    float Baslangic = 5000.0f;
    float Kesme = 0.0f;
    float Yogunluk = 0.02f;
    float Yukseklik = 0.2f;
    float Opaklik = 0.85f;
    FLinearColor Renk(0.46f, 0.43f, 0.65f, 1.0f);
    TArray<AMobilSisYoneticisi*> Eskiler;
    for (TActorIterator<AMobilSisYoneticisi> It(World); It; ++It) Eskiler.Add(*It);
    if (!Eskiler.IsEmpty())
    {
        AMobilSisYoneticisi* Eski = Eskiler[0];
        bEtkin = Eski->bSisiEtkinlestir;
        Baslangic = Eski->SisBaslangicMesafesi;
        Kesme = Eski->SisBitisMesafesi;
        Yogunluk = Eski->SisYogunlugu;
        Yukseklik = Eski->YukseklikDagilimi;
        Opaklik = Eski->MaksimumSisOpakligi;
        Renk = Eski->SisRengi;
    }
    for (AMobilSisYoneticisi* Eski : Eskiler) World->DestroyActor(Eski);

    AMobilSisYoneticisi* Sis = World->SpawnActor<AMobilSisYoneticisi>(AMobilSisYoneticisi::StaticClass(), FTransform::Identity);
    if (!Sis) return 3;
    Sis->bSisiEtkinlestir = bEtkin;
    Sis->SisBaslangicMesafesi = Baslangic;
    Sis->SisBitisMesafesi = Kesme;
    Sis->SisYogunlugu = Yogunluk;
    Sis->YukseklikDagilimi = Yukseklik;
    Sis->MaksimumSisOpakligi = Opaklik;
    Sis->SisRengi = Renk;
    Sis->SetActorLabel(TEXT("Mobil_Sis_Yoneticisi"));
    Sis->SetFolderPath(TEXT("YONETICILER"));
    Sis->RerunConstructionScripts();
    if (!FEditorFileUtils::SaveLevel(World->PersistentLevel, MapFilename)) return 4;
    UE_LOG(LogTemp, Warning, TEXT("MOBIL_SIS_EKLENDI %s"), *Sis->GetPathName());
    return 0;
}
