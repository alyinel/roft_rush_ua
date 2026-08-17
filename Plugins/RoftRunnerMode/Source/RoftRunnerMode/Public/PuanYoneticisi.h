#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PuanYoneticisi.generated.h"

class UKosucuModuBileseni;
class USceneComponent;
class USphereComponent;
class UStaticMesh;
class UStaticMeshComponent;

UENUM(BlueprintType, meta=(DisplayName="Puan Dizilim Tipi"))
enum class EPuanDizilimTipi : uint8
{
    Duz        UMETA(DisplayName="Düz Sıra"),
    Yukselen   UMETA(DisplayName="Yükselen Eğim"),
    Alcalan    UMETA(DisplayName="Alçalan Eğim"),
    ZiplamaYayi UMETA(DisplayName="Zıplama Yayı"),
    Rastgele   UMETA(DisplayName="Her Seferinde Rastgele")
};

USTRUCT(BlueprintType, meta=(DisplayName="Puan Mesh Ayarı"))
struct ROFTRUNNERMODE_API FPuanMeshAyari
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan", meta=(DisplayName="Puan Mesh'i"))
    TObjectPtr<UStaticMesh> Mesh = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan", meta=(DisplayName="Toplanınca Verilecek Puan", ClampMin="1"))
    int32 PuanDegeri = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan", meta=(DisplayName="Seçilme Ağırlığı", ClampMin="0.0"))
    float Agirlik = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Şerit", meta=(DisplayName="Sol Şeritte Çıkabilir"))
    bool bSolSerit = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Şerit", meta=(DisplayName="Orta Şeritte Çıkabilir"))
    bool bOrtaSerit = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Şerit", meta=(DisplayName="Sağ Şeritte Çıkabilir"))
    bool bSagSerit = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Görünüm", meta=(DisplayName="Temel Rotasyon"))
    FRotator TemelRotasyon = FRotator(0.0f, 90.0f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Görünüm", meta=(DisplayName="Dönme Hızı (Derece/Saniye)"))
    FRotator DonmeHizi = FRotator(0.0f, 180.0f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Görünüm", meta=(DisplayName="Ölçek", ClampMin="0.01"))
    FVector Olcek = FVector(0.5f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Toplama", meta=(DisplayName="Toplama Yarıçapı", ClampMin="1.0", ForceUnits="cm"))
    float ToplamaYaricapi = 75.0f;
};

USTRUCT(BlueprintType, meta=(DisplayName="Puan Mesafe Bölgesi"))
struct ROFTRUNNERMODE_API FPuanMesafeBolgesi
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bölge", meta=(DisplayName="Bölge Adı"))
    FText BolgeAdi;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mesafe", meta=(DisplayName="Başlangıç Metresi", ClampMin="0.0", ForceUnits="m"))
    float BaslangicMetresi = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mesafe", meta=(DisplayName="Bitiş Metresi (0 = Sonsuz)", ClampMin="0.0", ForceUnits="m"))
    float BitisMetresi = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sıklık", meta=(DisplayName="Puan Dizileri Arası En Az Mesafe", ClampMin="1.0", ForceUnits="m"))
    float MinDiziAraligi = 18.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sıklık", meta=(DisplayName="Puan Dizileri Arası En Fazla Mesafe", ClampMin="1.0", ForceUnits="m"))
    float MaxDiziAraligi = 32.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sıklık", meta=(DisplayName="Dizi Çıkmama İhtimali", ClampMin="0.0", ClampMax="1.0"))
    float BosGecmeIhtimali = 0.10f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dizilim", meta=(DisplayName="Dizilim Tipi"))
    EPuanDizilimTipi DizilimTipi = EPuanDizilimTipi::Rastgele;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dizilim", meta=(DisplayName="Dizideki Puan Sayısı", ClampMin="1", ClampMax="30"))
    int32 DizidekiPuanSayisi = 7;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dizilim", meta=(DisplayName="Puanlar Arası Mesafe", ClampMin="0.5", ForceUnits="m"))
    float PuanlarArasiMesafe = 1.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yükseklik", meta=(DisplayName="Zeminden Temel Yükseklik", ForceUnits="cm"))
    float TemelYukseklik = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yükseklik", meta=(DisplayName="Eğim / Yay Ek Yüksekliği", ClampMin="0.0", ForceUnits="cm"))
    float EkYukseklik = 220.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yüzey", meta=(DisplayName="Puanları Altındaki Yüzeye Göre Yerleştir"))
    bool bYuzeyiTakipEt = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puanlar", meta=(DisplayName="Bu Mesafede Çıkabilecek Puanlar", TitleProperty="Mesh"))
    TArray<FPuanMeshAyari> Puanlar;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPuanToplandi, int32, ToplananPuan, int32, ToplamPuan);

USTRUCT()
struct FPuanHavuzNesnesi
{
    GENERATED_BODY()
    UPROPERTY() TObjectPtr<USphereComponent> ToplamaAlani;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Mesh;
    float Metre = 0.0f;
    int32 Deger = 1;
    FRotator DonmeHizi = FRotator::ZeroRotator;
    bool bAktif = false;
};

UCLASS(BlueprintType, Blueprintable,
    HideCategories=(Transform, Rendering, Replication, Collision, HLOD, Physics, Networking, Input, Actor, LevelInstance, Cooking, DataLayers),
    meta=(DisplayName="Puan Yöneticisi"))
class ROFTRUNNERMODE_API APuanYoneticisi : public AActor
{
    GENERATED_BODY()

public:
    APuanYoneticisi();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void PostLoad() override;
    virtual void PostActorCreated() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Puan Yöneticisi")
    TObjectPtr<USceneComponent> Kok;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan Yöneticisi|Referans", meta=(DisplayName="Koşucu (Boşsa Oyuncu 0 Bulunur)"))
    TObjectPtr<AActor> KosucuReferansi = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan Yöneticisi|Üretim", meta=(DisplayName="Önde Üretme Mesafesi", ClampMin="10.0", ForceUnits="m"))
    float OndeUretmeMesafesi = 180.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan Yöneticisi|Üretim", meta=(DisplayName="Arkada Temizleme Mesafesi", ClampMin="1.0", ForceUnits="m"))
    float ArkadaTemizlemeMesafesi = 30.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan Yöneticisi|Üretim", meta=(DisplayName="İlk Puan Dizisi Metresi", ClampMin="0.0", ForceUnits="m"))
    float IlkPuanMetresi = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan Yöneticisi|Üretim", meta=(DisplayName="Başlangıç Güvenli Alanı", ClampMin="5.0", ForceUnits="m", ToolTip="İlk Puan Dizisi Metresi düşük ayarlansa bile bu mesafeden önce puan üretilmez."))
    float BaslangicGuvenliAlani = 20.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan Yöneticisi|Üretim", meta=(DisplayName="Yalnızca Koşu Başlayınca Puan Üret"))
    bool bKosuyuBekle = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan Yöneticisi|Yüzey", meta=(DisplayName="Yüzey Arama Yüksekliği", ClampMin="100.0", ForceUnits="cm"))
    float YuzeyAramaYuksekligi = 2000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan Yöneticisi|Rastgelelik", meta=(DisplayName="Sabit Rastgele Tohum Kullan"))
    bool bSabitTohum = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan Yöneticisi|Rastgelelik", meta=(DisplayName="Rastgele Tohum", EditCondition="bSabitTohum"))
    int32 RastgeleTohum = 2468;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puan Yöneticisi|Bölgeler", meta=(DisplayName="Metreye Göre Puan Bölgeleri", TitleProperty="BolgeAdi"))
    TArray<FPuanMesafeBolgesi> MesafeBolgeleri;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Puan Yöneticisi|Çalışma Bilgileri", meta=(DisplayName="Toplam Puan"))
    int32 ToplamPuan = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Puan Yöneticisi|Çalışma Bilgileri", meta=(DisplayName="Aktif Puan Nesnesi Sayısı"))
    int32 AktifPuanSayisi = 0;

    UPROPERTY(BlueprintAssignable, Category="Puan Yöneticisi|Olaylar", meta=(DisplayName="Puan Toplandı"))
    FPuanToplandi PuanToplandi;

    UFUNCTION(BlueprintCallable, Category="Puan Yöneticisi", meta=(DisplayName="Puan Sistemini Sıfırla"))
    void PuanSisteminiSifirla();

    UFUNCTION(BlueprintCallable, Category="Puan Yöneticisi", meta=(DisplayName="Puan Ekle"))
    void PuanEkle(int32 Miktar);

private:
    UFUNCTION()
    void ToplamaAlaninaGirildi(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UKosucuModuBileseni* KosucuBileseniniBul();
    const FPuanMesafeBolgesi* BolgeyiBul(float Metre) const;
    const FPuanMeshAyari* PuanSec(const FPuanMesafeBolgesi& Bolge, int32 Serit);
    FPuanHavuzNesnesi& HavuzdanAl();
    void DiziUret(float BaslangicMetresi, const FPuanMesafeBolgesi& Bolge);
    void HavuzaGonder(FPuanHavuzNesnesi& Nesne);
    void GeridekileriTemizle(float OyuncuMetresi);
    float YuzeyZBul(const FVector& Konum, bool bYuzeyiTakipEt) const;
    void VarsayilanBolgeleriOlustur();

    TWeakObjectPtr<UKosucuModuBileseni> KosucuBileseni;
    UPROPERTY(Transient) TArray<FPuanHavuzNesnesi> Nesneler;
    FRandomStream Rastgele;
    float SonrakiDiziMetresi = 0.0f;
};
