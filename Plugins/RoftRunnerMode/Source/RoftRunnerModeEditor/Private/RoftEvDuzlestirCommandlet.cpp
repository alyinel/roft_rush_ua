#include "RoftEvDuzlestirCommandlet.h"

#include "Editor.h"
#include "EditorLevelUtils.h"
#include "Engine/Level.h"
#include "Engine/LevelScriptActor.h"
#include "Engine/LevelStreaming.h"
#include "Engine/Brush.h"
#include "Engine/World.h"
#include "GameFramework/WorldSettings.h"
#include "FileHelpers.h"
#include "LevelUtils.h"
#include "Misc/PackageName.h"

URoftEvDuzlestirCommandlet::URoftEvDuzlestirCommandlet()
{
    IsClient = false;
    IsServer = false;
    IsEditor = true;
    LogToConsole = true;
    ShowErrorCount = true;
}

int32 URoftEvDuzlestirCommandlet::Main(const FString& Params)
{
    const FString MapPackage = TEXT("/Game/Levels/DefaultLevel");
    const FString MapFilename = FPackageName::LongPackageNameToFilename(
        MapPackage, FPackageName::GetMapPackageExtension());

    if (!FEditorFileUtils::LoadMap(MapFilename, false, false))
    {
        UE_LOG(LogTemp, Error, TEXT("ROOM_FLATTEN_CPP DefaultLevel yuklenemedi"));
        return 1;
    }

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World || !World->PersistentLevel)
    {
        UE_LOG(LogTemp, Error, TEXT("ROOM_FLATTEN_CPP Editor dunyasi bulunamadi"));
        return 2;
    }

    World->BlockTillLevelStreamingCompleted();

    TArray<ULevel*> ImportedLevels;
    for (ULevel* Level : World->GetLevels())
    {
        if (Level && Level != World->PersistentLevel &&
            Level->GetPackage()->GetName().Contains(TEXT("/Game/Levels/ImportedInteriors/")))
        {
            ImportedLevels.Add(Level);
        }
    }

    if (ImportedLevels.Num() != 5)
    {
        UE_LOG(LogTemp, Error, TEXT("ROOM_FLATTEN_CPP 5 yerine %d ev alt seviyesi bulundu"), ImportedLevels.Num());
        return 3;
    }

    if (FLevelUtils::IsLevelLocked(World->PersistentLevel))
    {
        FLevelUtils::ToggleLevelLock(World->PersistentLevel);
    }
    for (ULevel* Level : ImportedLevels)
    {
        if (FLevelUtils::IsLevelLocked(Level))
        {
            FLevelUtils::ToggleLevelLock(Level);
        }
    }

    int32 TotalCopied = 0;
    for (ULevel* SourceLevel : ImportedLevels)
    {
        TArray<AActor*> Actors;
        for (AActor* Actor : SourceLevel->Actors)
        {
            if (IsValid(Actor) &&
                !Actor->IsA<AWorldSettings>() &&
                !Actor->IsA<ALevelScriptActor>() &&
                !Actor->IsA<ABrush>())
            {
                Actors.Add(Actor);
            }
        }

        int32 Copied = 0;
        for (AActor* SourceActor : Actors)
        {
            const FTransform WorldTransform = SourceActor->GetActorTransform();
            AActor* NewActor = GEditor->AddActor(
                World->PersistentLevel,
                SourceActor->GetClass(),
                WorldTransform,
                true,
                RF_Transactional,
                false);

            if (!NewActor)
            {
                UE_LOG(LogTemp, Error, TEXT("ROOM_FLATTEN_CPP Aktor olusturulamadi: %s"), *SourceActor->GetPathName());
                return 4;
            }

            EditorUtilities::FCopyOptions CopyOptions(
                static_cast<EditorUtilities::ECopyOptions::Type>(
                    EditorUtilities::ECopyOptions::CallPostEditChangeProperty |
                    EditorUtilities::ECopyOptions::CallPostEditMove));
            EditorUtilities::CopyActorProperties(SourceActor, NewActor, CopyOptions);
            NewActor->SetActorTransform(WorldTransform, false, nullptr, ETeleportType::TeleportPhysics);
            NewActor->SetActorLabel(SourceActor->GetActorLabel(), false);
            NewActor->SetFolderPath(SourceActor->GetFolderPath());
            ++Copied;
        }

        if (Copied != Actors.Num())
        {
            UE_LOG(LogTemp, Error, TEXT("ROOM_FLATTEN_CPP Eksik kopyalama: %s %d/%d"),
                *SourceLevel->GetPackage()->GetName(), Copied, Actors.Num());
            return 4;
        }

        TotalCopied += Copied;
        UE_LOG(LogTemp, Warning, TEXT("ROOM_FLATTEN_CPP COPIED %s ACTORS=%d"),
            *SourceLevel->GetPackage()->GetName(), Copied);
    }

    int32 Removed = 0;
    for (ULevel* Level : ImportedLevels)
    {
        if (UEditorLevelUtils::RemoveLevelFromWorld(Level, true, true))
        {
            ++Removed;
        }
    }

    if (Removed != ImportedLevels.Num())
    {
        UE_LOG(LogTemp, Error, TEXT("ROOM_FLATTEN_CPP Alt seviyeler kaldirilamadi: %d/%d"),
            Removed, ImportedLevels.Num());
        return 5;
    }

    if (!FEditorFileUtils::SaveLevel(World->PersistentLevel, MapFilename))
    {
        UE_LOG(LogTemp, Error, TEXT("ROOM_FLATTEN_CPP DefaultLevel kaydedilemedi"));
        return 6;
    }

    UE_LOG(LogTemp, Warning, TEXT("ROOM_FLATTEN_CPP SUCCESS COPIED=%d REMOVED=%d"), TotalCopied, Removed);
    return 0;
}
