#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MoverSimulationTypes.h"
#include "KosucuModuTipleri.h"
#include "KosucuModuBileseni.generated.h"

class APlayerController;
class UMoverComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FKosucuSeviyeDegisti, int32, YeniSeviye, EKosucuAnimasyonDurumu, YeniDurum);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FKosucuSeritDegisti, int32, YeniSerit);

UCLASS(ClassGroup=(KosucuModu), BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent, DisplayName="Koşucu Modu Bileşeni"))
class ROFTRUNNERMODE_API UKosucuModuBileseni : public UActorComponent, public IMoverInputProducerInterface
{
    GENERATED_BODY()

public:
    UKosucuModuBileseni();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    virtual void ProduceInput_Implementation(int32 SimTimeMs, FMoverInputCmdContext& InputCmdResult) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Koşucu Modu", meta=(DisplayName="Koşucu Modu Ayarları", ShowOnlyInnerProperties))
    FKosucuModuAyarlari Ayarlar;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Koşucu Modu|Çalışma Bilgileri", meta=(DisplayName="Koşu Aktif"))
    bool bKosuyor = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Koşucu Modu|Çalışma Bilgileri", meta=(DisplayName="Gidilen Metre", ForceUnits="m"))
    float GidilenMetre = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Koşucu Modu|Çalışma Bilgileri", meta=(DisplayName="Güncel Hız", ForceUnits="cm/s"))
    float GuncelHiz = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Koşucu Modu|Çalışma Bilgileri", meta=(DisplayName="Hedef Hız", ForceUnits="cm/s"))
    float HedefHiz = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Koşucu Modu|Çalışma Bilgileri", meta=(DisplayName="Güncel Şerit"))
    int32 GuncelSerit = 1;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Koşucu Modu|Çalışma Bilgileri", meta=(DisplayName="Güncel Hız Seviyesi"))
    int32 GuncelSeviye = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Koşucu Modu|Çalışma Bilgileri", meta=(DisplayName="Animasyon Durumu"))
    EKosucuAnimasyonDurumu AnimasyonDurumu = EKosucuAnimasyonDurumu::NormalKosu;

    UPROPERTY(BlueprintAssignable, Category="Koşucu Modu|Olaylar", meta=(DisplayName="Hız Seviyesi Değişti"))
    FKosucuSeviyeDegisti HizSeviyesiDegisti;

    UPROPERTY(BlueprintAssignable, Category="Koşucu Modu|Olaylar", meta=(DisplayName="Şerit Değişti"))
    FKosucuSeritDegisti SeritDegisti;

    UFUNCTION(BlueprintCallable, Category="Koşucu Modu", meta=(DisplayName="Koşuyu Başlat"))
    void KosuyuBaslat();

    UFUNCTION(BlueprintCallable, Category="Koşucu Modu", meta=(DisplayName="Koşuyu Durdur"))
    void KosuyuDurdur();

    UFUNCTION(BlueprintCallable, Category="Koşucu Modu", meta=(DisplayName="Koşuyu Sıfırla"))
    void KosuyuSifirla();

    UFUNCTION(BlueprintCallable, Category="Koşucu Modu|Şerit", meta=(DisplayName="Sol Şeride Geç"))
    void SolSerideGec();

    UFUNCTION(BlueprintCallable, Category="Koşucu Modu|Şerit", meta=(DisplayName="Sağ Şeride Geç"))
    void SagSerideGec();

    UFUNCTION(BlueprintCallable, Category="Koşucu Modu|Şerit", meta=(DisplayName="Belirtilen Şeride Geç"))
    void SerideGec(int32 YeniSerit);

    UFUNCTION(BlueprintPure, Category="Koşucu Modu|Parkur", meta=(DisplayName="Parkur Başlangıç Merkezi"))
    FVector ParkurBaslangicMerkeziniGetir() const { return ParkurMerkezKonumu; }

    UFUNCTION(BlueprintPure, Category="Koşucu Modu|Parkur", meta=(DisplayName="Koşu Yönü"))
    FVector KosuYonunuGetir() const { return KosuYonu; }

    UFUNCTION(BlueprintPure, Category="Koşucu Modu|Parkur", meta=(DisplayName="Parkur Sağ Yönü"))
    FVector SagYonunuGetir() const { return SagYonu; }

    UFUNCTION(BlueprintPure, Category="Koşucu Modu|Şerit", meta=(DisplayName="Şerit Dünya Konumu"))
    FVector SeritDunyaKonumunuGetir(int32 Serit, float IleriMetre, float Yukseklik = 0.0f) const;

    void AyarlariUygula(const FKosucuModuAyarlari& YeniAyarlar);

private:
    void BaslangicReferansiniOlustur();
    void HizSeviyesiniGuncelle(float DeltaTime);
    void SeritKontrolunuGuncelle(float DeltaTime);
    void MobilDokunmatigiGuncelle(APlayerController* Kontrolcu);
    void MoverAyarlariniUygula();
    void GameAnimationSampleHizSiniriniUygula();
    void SprintDurumunuUygula();
    APlayerController* OyuncuKontrolcusunuBul() const;
    float SeritOfsetiniHesapla(int32 Serit) const;

    TWeakObjectPtr<UMoverComponent> MoverBileseni;
    FVector BaslangicKonumu = FVector::ZeroVector;
    FVector ParkurMerkezKonumu = FVector::ZeroVector;
    FVector KosuYonu = FVector::ForwardVector;
    FVector SagYonu = FVector::RightVector;
    FVector IstekHizi = FVector::ZeroVector;
    float GecenSure = 0.0f;
    float AktifSeviyeGecisSuresi = 0.5f;
    bool bReferansHazir = false;
    bool bOtomatikBaslatildi = false;
    bool bIlkMetreDogrulandi = false;
    bool bKararliHizDogrulandi = false;
    bool bDokunmaAktif = false;
    bool bMobilZiplamaIstegi = false;
    FVector2D DokunmaBaslangici = FVector2D::ZeroVector;
};
