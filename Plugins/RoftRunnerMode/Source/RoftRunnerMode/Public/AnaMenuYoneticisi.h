#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AnaMenuYoneticisi.generated.h"

class ACameraActor;
class UAnaMenuWidget;
class UAnimInstance;
class UAnimSequenceBase;
class USceneComponent;
class USceneCaptureComponent2D;
class USkeletalMesh;
class USkeletalMeshComponent;
class UTexture2D;
class UTextureRenderTarget2D;
class UMaterialInterface;

USTRUCT(BlueprintType, meta=(DisplayName="Menü Karakter Ayarı"))
struct ROFTRUNNERMODE_API FMenuKarakterAyari
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Karakter", meta=(DisplayName="Karakter Adı"))
    FText KarakterAdi;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Karakter", meta=(DisplayName="Karakter Skeletal Mesh'i"))
    TObjectPtr<USkeletalMesh> SkeletalMesh = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Karakter", meta=(DisplayName="Karakter Materyalleri"))
    TArray<TObjectPtr<UMaterialInterface>> Materyaller;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animasyon", meta=(DisplayName="Animasyon Blueprint Sınıfı"))
    TSubclassOf<UAnimInstance> AnimasyonSinifi;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animasyon", meta=(DisplayName="Ana Bekleme Animasyonu"))
    TObjectPtr<UAnimSequenceBase> BeklemeAnimasyonu = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animasyon", meta=(DisplayName="Rastgele Ek Animasyonlar"))
    TArray<TObjectPtr<UAnimSequenceBase>> EkAnimasyonlar;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animasyon", meta=(DisplayName="Seçilme Animasyonu"))
    TObjectPtr<UAnimSequenceBase> SecilmeAnimasyonu = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animasyon", meta=(DisplayName="Oyuna Başlama Animasyonu"))
    TObjectPtr<UAnimSequenceBase> BaslamaAnimasyonu = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yerleşim", meta=(DisplayName="Menü Konum Ofseti", ForceUnits="cm"))
    FVector KonumOfseti = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yerleşim", meta=(DisplayName="Menü Rotasyonu"))
    FRotator Rotasyon = FRotator::ZeroRotator;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yerleşim", meta=(DisplayName="Menü Ölçeği", ClampMin="0.01"))
    FVector Olcek = FVector::OneVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Kilit", meta=(DisplayName="Karakter Kullanılabilir"))
    bool bKullanilabilir = true;
};

USTRUCT(BlueprintType, meta=(DisplayName="Ana Menü Görsel Ayarları"))
struct ROFTRUNNERMODE_API FAnaMenuGorselAyarlari
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yazılar", meta=(DisplayName="Oyna Yazısı"))
    FText OynaYazisi = FText::FromString(TEXT("OYNA"));

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yazılar", meta=(DisplayName="Karakterler Yazısı"))
    FText KarakterlerYazisi = FText::FromString(TEXT("KARAKTERLER"));

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yazılar", meta=(DisplayName="Mağaza Yazısı"))
    FText MagazaYazisi = FText::FromString(TEXT("MAĞAZA"));

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Yazılar", meta=(DisplayName="Görevler Yazısı"))
    FText GorevlerYazisi = FText::FromString(TEXT("GÖREVLER"));

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Renkler", meta=(DisplayName="Ana Vurgu Rengi"))
    FLinearColor VurguRengi = FLinearColor(1.0f, 0.48f, 0.03f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Renkler", meta=(DisplayName="Panel Rengi"))
    FLinearColor PanelRengi = FLinearColor(0.02f, 0.08f, 0.16f, 0.82f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Renkler", meta=(DisplayName="Yazı Rengi"))
    FLinearColor YaziRengi = FLinearColor::White;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="İkonlar", meta=(DisplayName="Logo"))
    TObjectPtr<UTexture2D> Logo = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="İkonlar", meta=(DisplayName="Play İkonu"))
    TObjectPtr<UTexture2D> OynaIkonu = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="İkonlar", meta=(DisplayName="Karakter İkonu"))
    TObjectPtr<UTexture2D> KarakterIkonu = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="İkonlar", meta=(DisplayName="Mağaza İkonu"))
    TObjectPtr<UTexture2D> MagazaIkonu = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="İkonlar", meta=(DisplayName="Görev İkonu"))
    TObjectPtr<UTexture2D> GorevIkonu = nullptr;
};

UCLASS(BlueprintType, Blueprintable,
    HideCategories=(Transform, Rendering, Replication, Collision, HLOD, Physics, Networking, Input, Actor, LevelInstance, Cooking, DataLayers, Tags, Activation, ComponentTick, Navigation, Variable, Sockets, Events),
    meta=(DisplayName="Ana Menü Yöneticisi"))
class ROFTRUNNERMODE_API AAnaMenuYoneticisi : public AActor
{
    GENERATED_BODY()

public:
    AAnaMenuYoneticisi();
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ana Menü")
    TObjectPtr<USceneComponent> Kok;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ana Menü|Karakter Vitrini", meta=(DisplayName="Vitrin Karakteri"))
    TObjectPtr<USkeletalMeshComponent> VitrinKarakteri;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ana Menü|Karakter Vitrini", meta=(DisplayName="Karakter UI Kamerası"))
    TObjectPtr<USceneCaptureComponent2D> KarakterYakalamaKamerasi;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|1 - Kamera Geçişi", meta=(DisplayName="Ana Menü Arka Plan Kamerası"))
    TObjectPtr<ACameraActor> MenuKamerasi = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|1 - Kamera Geçişi", meta=(DisplayName="Yumuşak Kamera Geçiş Süresi", ClampMin="0.0", ForceUnits="s"))
    float KameraGecisSuresi = 1.25f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|1 - Kamera Geçişi", meta=(DisplayName="Otomatik Kamera Mesafesi", ClampMin="100.0", ForceUnits="cm"))
    float OtomatikKameraMesafesi = 550.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|1 - Kamera Geçişi", meta=(DisplayName="Otomatik Kamera Yüksekliği", ForceUnits="cm"))
    float OtomatikKameraYuksekligi = 130.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|1 - Kamera Geçişi", meta=(DisplayName="Otomatik Kamera Bakış Yüksekliği", ForceUnits="cm"))
    float KameraBakisYuksekligi = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|1 - Kamera Geçişi", meta=(DisplayName="Yumuşak Geçiş Yerine Kararma Kullan"))
    bool bGecisteKararmaKullan = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|2 - Menü Karakteri", meta=(DisplayName="Karakter Görüntü Genişliği", ClampMin="256", ClampMax="2048"))
    int32 KarakterRenderGenisligi = 1024;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|2 - Menü Karakteri", meta=(DisplayName="Karakter Görüntü Yüksekliği", ClampMin="256", ClampMax="2048"))
    int32 KarakterRenderYuksekligi = 1024;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|2 - Menü Karakteri", meta=(DisplayName="Karakter Çekim Uzaklığı", ClampMin="100.0", ForceUnits="cm"))
    float KarakterKameraUzakligi = 400.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|2 - Menü Karakteri", meta=(DisplayName="Karakter Çekim Yüksekliği", ForceUnits="cm"))
    float KarakterKameraBakisYuksekligi = 95.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|2 - Menü Karakteri", meta=(DisplayName="Karakter Gösterim Noktası (İsteğe Bağlı)"))
    TObjectPtr<AActor> KarakterGosterimNoktasi = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|2 - Menü Karakteri", meta=(DisplayName="Seçilebilir Menü Karakterleri", TitleProperty="KarakterAdi"))
    TArray<FMenuKarakterAyari> MenuKarakterleri;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|2 - Menü Karakteri", meta=(DisplayName="Başlangıçta Seçili Karakter", ClampMin="0"))
    int32 BaslangicKarakteri = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|3 - Animasyon", meta=(DisplayName="En Az Ek Animasyon Aralığı", ClampMin="1.0", ForceUnits="s"))
    float MinEkAnimasyonAraligi = 5.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|3 - Animasyon", meta=(DisplayName="En Fazla Ek Animasyon Aralığı", ClampMin="1.0", ForceUnits="s"))
    float MaxEkAnimasyonAraligi = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|4 - Arayüz ve İkonlar", meta=(DisplayName="Özel Menü Widget Sınıfı (Boşsa Hazır Menü)"))
    TSubclassOf<UAnaMenuWidget> MenuWidgetSinifi;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|4 - Arayüz ve İkonlar", meta=(DisplayName="Türkçe Görsel ve İkon Ayarları", ShowOnlyInnerProperties))
    FAnaMenuGorselAyarlari GorselAyarlar;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|0 - Başlangıç", meta=(DisplayName="Oyun Açılınca Ana Menüyü Göster"))
    bool bOtomatikMenuyuAc = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ana Menü Ayarları|0 - Başlangıç", meta=(DisplayName="Oyna Sonrası Koşuyu Otomatik Başlat"))
    bool bPlaySonrasiKosuyuBaslat = true;

    UFUNCTION(BlueprintCallable, Category="Ana Menü", meta=(DisplayName="Ana Menüyü Aç"))
    void MenuyuAc();

    UFUNCTION(BlueprintCallable, Category="Ana Menü", meta=(DisplayName="Oyunu Başlat"))
    void OyunuBaslat();

    UFUNCTION(BlueprintCallable, Category="Ana Menü|Karakter", meta=(DisplayName="Sonraki Karakter"))
    void SonrakiKarakter();

    UFUNCTION(BlueprintCallable, Category="Ana Menü|Karakter", meta=(DisplayName="Önceki Karakter"))
    void OncekiKarakter();

    UFUNCTION(BlueprintPure, Category="Ana Menü|Karakter", meta=(DisplayName="Seçili Karakter Adı"))
    FText SeciliKarakterAdiniGetir() const;

    UFUNCTION(BlueprintPure, Category="Ana Menü|Karakter", meta=(DisplayName="Karakter Render Target"))
    UTextureRenderTarget2D* KarakterRenderTargetiniGetir() const { return KarakterRenderTarget; }

    UFUNCTION(BlueprintPure, Category="Ana Menü|Karakter", meta=(DisplayName="Seçili Karakter Sırası"))
    int32 SeciliKarakterSirasiniGetir() const { return SeciliKarakter; }

private:
    void KarakteriUygula(bool bSecimAnimasyonu);
    void BeklemeAnimasyonunaDon();
    void RastgeleAnimasyonOynat();
    void OyuncuyaSeciliKarakteriUygula();
    void KosuyuGecisSonundaBaslat();
    void KamerayiOyuncuyaKes();
    void OtomatikKurulumuYap();
    APlayerController* OyuncuKontrolcusunuGetir() const;

    UPROPERTY(Transient) TObjectPtr<UAnaMenuWidget> MenuWidget;
    UPROPERTY(Transient) TObjectPtr<UTextureRenderTarget2D> KarakterRenderTarget;
    int32 SeciliKarakter = 0;
    FTimerHandle AnimasyonZamanlayicisi;
    FTimerHandle BeklemeyeDonmeZamanlayicisi;
    FTimerHandle OyunBaslatmaZamanlayicisi;
    FTimerHandle KameraKesmeZamanlayicisi;
    bool bKosucuOtomatikBaslatmaEskiDegeri = true;
    bool bKosucuAyariSaklandi = false;
};
