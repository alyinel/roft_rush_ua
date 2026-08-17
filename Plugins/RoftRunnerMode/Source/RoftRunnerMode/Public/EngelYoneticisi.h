#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EngelYoneticisi.generated.h"

class UKosucuModuBileseni;
class USceneComponent;
class UStaticMesh;
class UStaticMeshComponent;

USTRUCT(BlueprintType, meta=(DisplayName="Engel Mesh Ayarı"))
struct ROFTRUNNERMODE_API FEngelMeshAyari
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel", meta=(DisplayName="Engel Mesh'i"))
    TObjectPtr<UStaticMesh> Mesh = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel", meta=(DisplayName="Seçilme Ağırlığı", ClampMin="0.0"))
    float Agirlik = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Şerit", meta=(DisplayName="Sol Şeritte Çıkabilir"))
    bool bSolSerit = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Şerit", meta=(DisplayName="Orta Şeritte Çıkabilir"))
    bool bOrtaSerit = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Şerit", meta=(DisplayName="Sağ Şeritte Çıkabilir"))
    bool bSagSerit = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform", meta=(DisplayName="Temel Konum Ofseti", ForceUnits="cm"))
    FVector KonumOfseti = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform", meta=(DisplayName="Rastgele Konum Sapması (+/-)", ForceUnits="cm"))
    FVector RastgeleKonumSapmasi = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform", meta=(DisplayName="Temel Rotasyon"))
    FRotator Rotasyon = FRotator::ZeroRotator;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform", meta=(DisplayName="Rastgele Rotasyon Sapması (+/-)"))
    FRotator RastgeleRotasyonSapmasi = FRotator::ZeroRotator;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform", meta=(DisplayName="Ölçek", ClampMin="0.01"))
    FVector Olcek = FVector::OneVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Çarpışma", meta=(DisplayName="Çarpışma Profili"))
    FName CarpismaProfili = TEXT("BlockAll");
};

USTRUCT(BlueprintType, meta=(DisplayName="Engel Mesafe Bölgesi"))
struct ROFTRUNNERMODE_API FEngelMesafeBolgesi
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bölge", meta=(DisplayName="Bölge Adı"))
    FText BolgeAdi;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mesafe", meta=(DisplayName="Başlangıç Metresi", ClampMin="0.0", ForceUnits="m"))
    float BaslangicMetresi = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mesafe", meta=(DisplayName="Bitiş Metresi (0 = Sonsuz)", ClampMin="0.0", ForceUnits="m"))
    float BitisMetresi = 500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yoğunluk", meta=(DisplayName="Satırlar Arası En Az Mesafe", ClampMin="1.0", ForceUnits="m"))
    float MinSatirAraligi = 12.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yoğunluk", meta=(DisplayName="Satırlar Arası En Fazla Mesafe", ClampMin="1.0", ForceUnits="m"))
    float MaxSatirAraligi = 22.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yoğunluk", meta=(DisplayName="Boş Satır İhtimali", ClampMin="0.0", ClampMax="1.0"))
    float BosSatirIhtimali = 0.10f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yoğunluk", meta=(DisplayName="Bir Satırdaki En Fazla Engel", ClampMin="1", ClampMax="2"))
    int32 SatirdakiMaksimumEngel = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engeller", meta=(DisplayName="Bu Mesafede Çıkabilecek Engeller", TitleProperty="Mesh"))
    TArray<FEngelMeshAyari> Engeller;
};

UCLASS(BlueprintType, Blueprintable,
    HideCategories=(Transform, Rendering, Replication, Collision, HLOD, Physics, Networking, Input, Actor, LevelInstance, Cooking, DataLayers),
    meta=(DisplayName="Engel Yöneticisi"))
class ROFTRUNNERMODE_API AEngelYoneticisi : public AActor
{
    GENERATED_BODY()

public:
    AEngelYoneticisi();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void PostLoad() override;
    virtual void PostActorCreated() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Engel Yöneticisi")
    TObjectPtr<USceneComponent> Kok;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel Yöneticisi|Referans", meta=(DisplayName="Koşucu (Boşsa Oyuncu 0 Bulunur)"))
    TObjectPtr<AActor> KosucuReferansi = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel Yöneticisi|Mesafe", meta=(DisplayName="Önde Üretme Mesafesi", ClampMin="10.0", ForceUnits="m"))
    float OndeUretmeMesafesi = 180.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel Yöneticisi|Mesafe", meta=(DisplayName="Arkada Temizleme Mesafesi", ClampMin="1.0", ForceUnits="m"))
    float ArkadaTemizlemeMesafesi = 30.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel Yöneticisi|Mesafe", meta=(DisplayName="İlk Engel Metresi", ClampMin="0.0", ForceUnits="m"))
    float IlkEngelMetresi = 20.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel Yöneticisi|Mesafe", meta=(DisplayName="Başlangıç Güvenli Alanı", ClampMin="5.0", ForceUnits="m", ToolTip="İlk Engel Metresi yanlışlıkla düşük ayarlansa bile bu mesafeden önce engel üretilmez."))
    float BaslangicGuvenliAlani = 35.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel Yöneticisi|Mesafe", meta=(DisplayName="Yalnızca Koşu Başlayınca Engel Üret"))
    bool bKosuyuBekle = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel Yöneticisi|Zemin", meta=(DisplayName="Engelleri Otomatik Zemine Oturt"))
    bool bZemineOtomatikOturt = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel Yöneticisi|Zemin", meta=(DisplayName="Zemin Arama Yüksekliği", EditCondition="bZemineOtomatikOturt", ClampMin="100.0", ForceUnits="cm"))
    float ZeminAramaYuksekligi = 2000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel Yöneticisi|Rastgelelik", meta=(DisplayName="Sabit Rastgele Tohum Kullan"))
    bool bSabitTohum = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel Yöneticisi|Rastgelelik", meta=(DisplayName="Rastgele Tohum", EditCondition="bSabitTohum"))
    int32 RastgeleTohum = 1337;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel Yöneticisi|Rastgelelik", meta=(DisplayName="Aynı Mesh Arka Arkaya Çıkmasın"))
    bool bAyniMeshTekrarlanmasin = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Engel Yöneticisi|Bölgeler", meta=(DisplayName="Metreye Göre Engel Bölgeleri", TitleProperty="BolgeAdi"))
    TArray<FEngelMesafeBolgesi> MesafeBolgeleri;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Engel Yöneticisi|Çalışma Bilgileri", meta=(DisplayName="Aktif Engel Sayısı"))
    int32 AktifEngelSayisi = 0;

    UFUNCTION(BlueprintCallable, Category="Engel Yöneticisi", meta=(DisplayName="Engelleri Sıfırla"))
    void EngelleriSifirla();

private:
    struct FAktifEngel { TObjectPtr<UStaticMeshComponent> Bilesen; float Metre = 0.0f; };
    UKosucuModuBileseni* KosucuBileseniniBul();
    const FEngelMesafeBolgesi* BolgeyiBul(float Metre) const;
    const FEngelMeshAyari* EngelSec(const FEngelMesafeBolgesi& Bolge, int32 Serit);
    UStaticMeshComponent* HavuzdanAl();
    void SatirUret(float Metre, const FEngelMesafeBolgesi& Bolge);
    void GeridekileriHavuzaGonder(float OyuncuMetresi);
    float AralikSec(const FEngelMesafeBolgesi& Bolge);
    void VarsayilanBolgeleriOlustur();
    float ZeminYuksekliginiBul(const FVector& Konum) const;
    float MeshAltNoktasiniHesapla(const UStaticMesh* Mesh, const FRotator& Rotasyon, const FVector& Olcek) const;

    TWeakObjectPtr<UKosucuModuBileseni> KosucuBileseni;
    TArray<FAktifEngel> AktifEngeller;
    TArray<TObjectPtr<UStaticMeshComponent>> BosHavuz;
    FRandomStream Rastgele;
    float SonrakiUretimMetresi = 0.0f;
    TWeakObjectPtr<UStaticMesh> SonKullanilanMesh;
};
