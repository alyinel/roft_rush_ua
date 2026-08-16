#include "KosucuModuDunyaAltSistemi.h"

#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "KosucuModuBileseni.h"
#include "KosucuModuProjeAyarlari.h"
#include "KosucuModuYoneticisi.h"
#include "MoverComponent.h"

bool UKosucuModuDunyaAltSistemi::ShouldCreateSubsystem(UObject* Outer) const
{
    const UWorld* World = Cast<UWorld>(Outer);
    return World && (World->WorldType == EWorldType::Game || World->WorldType == EWorldType::PIE);
}

void UKosucuModuDunyaAltSistemi::Tick(float DeltaTime)
{
    if (!KosucuBileseni.IsValid())
    {
        OyuncuyaKosucuBileseniEkle();
    }
}

TStatId UKosucuModuDunyaAltSistemi::GetStatId() const
{
    RETURN_QUICK_DECLARE_CYCLE_STAT(UKosucuModuDunyaAltSistemi, STATGROUP_Tickables);
}

void UKosucuModuDunyaAltSistemi::OyuncuyaKosucuBileseniEkle()
{
    UWorld* World = GetWorld();
    APawn* Oyuncu = World ? UGameplayStatics::GetPlayerPawn(World, 0) : nullptr;
    if (!IsValid(Oyuncu))
    {
        return;
    }

    UKosucuModuBileseni* Bilesen = Oyuncu->FindComponentByClass<UKosucuModuBileseni>();
    if (!Bilesen)
    {
        Bilesen = NewObject<UKosucuModuBileseni>(Oyuncu, TEXT("KosucuModuBileseni"));
        Oyuncu->AddInstanceComponent(Bilesen);
        Bilesen->RegisterComponent();
    }

    FKosucuModuAyarlari KullanilacakAyarlar = GetDefault<UKosucuModuProjeAyarlari>()->Ayarlar;
    for (TActorIterator<AKosucuModuYoneticisi> It(World); It; ++It)
    {
        if (It->bBuYoneticiyiKullan)
        {
            KullanilacakAyarlar = It->Ayarlar;
            break;
        }
    }

    Bilesen->AyarlariUygula(KullanilacakAyarlar);

    if (UMoverComponent* Mover = Oyuncu->FindComponentByClass<UMoverComponent>())
    {
        Mover->InputProducers.AddUnique(Bilesen);
    }

    KosucuBileseni = Bilesen;

    UE_LOG(LogTemp, Display, TEXT("Koşucu Modu oyuncuya bağlandı: %s | 3 görünmez şerit | İlk hedef hız: %.0f cm/s"),
        *Oyuncu->GetName(), Bilesen->HedefHiz);
}
