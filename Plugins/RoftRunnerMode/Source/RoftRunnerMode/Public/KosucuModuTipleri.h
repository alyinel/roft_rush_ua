#pragma once

#include "CoreMinimal.h"
#include "InputCoreTypes.h"
#include "KosucuModuTipleri.generated.h"

UENUM(BlueprintType, meta=(DisplayName="Koşucu Animasyon Durumu"))
enum class EKosucuAnimasyonDurumu : uint8
{
    // Dahili adlar eski kayıtlı haritaları bozmamak için korunuyor.
    NormalKosu UMETA(DisplayName="Yürüme"),
    HizliKosu  UMETA(DisplayName="Normal Koşu"),
    Sprint     UMETA(DisplayName="Sprint")
};

USTRUCT(BlueprintType, meta=(DisplayName="Koşucu Hız Seviyesi"))
struct ROFTRUNNERMODE_API FKosucuHizSeviyesi
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Seviye", meta=(DisplayName="Başlangıç Metresi", ClampMin="0.0", ForceUnits="m"))
    float BaslangicMetresi = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Seviye", meta=(DisplayName="Hedef Hız", ClampMin="0.0", ForceUnits="cm/s"))
    float HedefHiz = 450.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Seviye", meta=(DisplayName="Animasyon Durumu"))
    EKosucuAnimasyonDurumu AnimasyonDurumu = EKosucuAnimasyonDurumu::NormalKosu;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Seviye", meta=(DisplayName="Hıza Geçiş Süresi", ClampMin="0.0", ForceUnits="s"))
    float HizaGecisSuresi = 1.5f;
};

USTRUCT(BlueprintType, meta=(DisplayName="Koşucu Modu Ayarları"))
struct ROFTRUNNERMODE_API FKosucuModuAyarlari
{
    GENERATED_BODY()

    FKosucuModuAyarlari();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Genel", meta=(DisplayName="Koşucu Modu Aktif"))
    bool bKosucuModuAktif = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Genel", meta=(DisplayName="Otomatik Başlat"))
    bool bOtomatikBaslat = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Genel", meta=(DisplayName="Başlangıç Gecikmesi", EditCondition="bOtomatikBaslat", ClampMin="0.0", ForceUnits="s"))
    float BaslangicGecikmesi = 0.75f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Hız", meta=(DisplayName="Metreye Göre Hız Seviyeleri", TitleProperty="BaslangicMetresi"))
    TArray<FKosucuHizSeviyesi> HizSeviyeleri;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Hız", meta=(DisplayName="Son Seviyeden Sonra Hızlanmaya Devam Et"))
    bool bSonSeviyedenSonraHizlan = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Hız", meta=(DisplayName="Her 100 Metrede Ek Hız", EditCondition="bSonSeviyedenSonraHizlan", ClampMin="0.0", ForceUnits="cm/s"))
    float HerYuzMetredeEkHiz = 25.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Üç Şerit", meta=(DisplayName="Şerit Sayısı", ClampMin="3", ClampMax="3"))
    int32 SeritSayisi = 3;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Üç Şerit", meta=(DisplayName="Başlangıç Şeridi (0 Sol, 1 Orta, 2 Sağ)", ClampMin="0", ClampMax="2"))
    int32 BaslangicSeridi = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Üç Şerit", meta=(DisplayName="Şeritler Arası Mesafe", ClampMin="50.0", ForceUnits="cm"))
    float SeritAraligi = 250.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Üç Şerit", meta=(DisplayName="Şerit Geçiş Süresi", ClampMin="0.05", ForceUnits="s"))
    float SeritGecisSuresi = 0.28f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Üç Şerit", meta=(DisplayName="Maksimum Şerit Geçiş Hızı", ClampMin="1.0", ForceUnits="cm/s"))
    float MaksimumSeritGecisHizi = 1400.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Üç Şerit", meta=(DisplayName="Şerit Merkezleme Sertliği", ClampMin="0.1"))
    float SeritMerkezlemeSertligi = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Kontroller", meta=(DisplayName="Sol Şerit Tuşu"))
    FKey SolSeritTusu = EKeys::A;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Kontroller", meta=(DisplayName="Sağ Şerit Tuşu"))
    FKey SagSeritTusu = EKeys::D;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Kontroller", meta=(DisplayName="Alternatif Sol Tuş"))
    FKey AlternatifSolTusu = EKeys::Left;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Kontroller", meta=(DisplayName="Alternatif Sağ Tuş"))
    FKey AlternatifSagTusu = EKeys::Right;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mobil Dokunmatik", meta=(DisplayName="Kaydırma Kontrollerini Etkinleştir"))
    bool bMobilKaydirmaKontrolleri = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mobil Dokunmatik", meta=(DisplayName="En Az Kaydırma Mesafesi", ClampMin="20.0", ForceUnits="px"))
    float EnAzKaydirmaMesafesi = 70.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Zıplama", meta=(DisplayName="Zıplama Yukarı Hızı", ClampMin="0.0", ForceUnits="cm/s"))
    float ZiplamaYukariHizi = 700.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Zıplama", meta=(DisplayName="Zıplama / Engel Geçme Tuşu"))
    FKey ZiplamaTusu = EKeys::SpaceBar;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Gelişmiş", meta=(DisplayName="Başlangıç Yönünü Kilitle"))
    bool bBaslangicYonunuKilitle = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Gelişmiş", meta=(DisplayName="Geriye Gidilen Mesafeyi Sayma"))
    bool bSadeceIleriMesafeyiSay = true;
};
