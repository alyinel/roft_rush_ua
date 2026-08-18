#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MobilSisYoneticisi.generated.h"

/** Mobil icin ucuz, volumetrik olmayan uzaklik sisi. */
UCLASS(DisplayName="Mobil Sis Yöneticisi")
class ROFTRUNNERMODE_API AMobilSisYoneticisi : public AActor
{
    GENERATED_BODY()

public:
    AMobilSisYoneticisi();
    virtual void BeginPlay() override;
    virtual void OnConstruction(const FTransform& Transform) override;
#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|1 - Genel", meta=(DisplayName="Sisi Etkinleştir"))
    bool bSisiEtkinlestir = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|1 - Genel", meta=(DisplayName="100 Metre Sonrasını Gizleme Modu", ToolTip="Açıldığında aşağıdaki metre ayarlarından sis başlangıcı ve yoğunluğu otomatik hesaplanır."))
    bool bMesafeyeGoreGizle = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|2 - Görüş Mesafesi", meta=(DisplayName="Tam Gizleme Mesafesi", ClampMin="10", ClampMax="1000", UIMin="25", UIMax="300", ForceUnits="m", EditCondition="bMesafeyeGoreGizle", ToolTip="Bu mesafeye gelindiğinde görüntünün sis içinde kaybolması hedeflenir. 100 = karakterden 100 metre sonrası."))
    float TamGizlemeMesafesiMetre = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|2 - Görüş Mesafesi", meta=(DisplayName="Sis Geçiş Uzunluğu", ClampMin="1", ClampMax="200", UIMin="5", UIMax="100", ForceUnits="m", EditCondition="bMesafeyeGoreGizle", ToolTip="Sis tam gizleme mesafesinden kaç metre önce oluşmaya başlasın. Örnek: 30 ise sis 70 metrede başlar, 100 metrede yoğunlaşır."))
    float SisGecisUzunluguMetre = 30.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|2 - Görüş Mesafesi", meta=(DisplayName="Uzağı Gizleme Gücü", ClampMin="0.01", ClampMax="10", UIMin="0.1", UIMax="3", EditCondition="bMesafeyeGoreGizle", ToolTip="100 metre civarının ne kadar sert kapanacağını belirler. Uzak hâlâ görünüyorsa yükseltin."))
    float UzakligiGizlemeGucu = 0.25f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|2 - Görüş Mesafesi", meta=(DisplayName="Ek Yoğunluk Çarpanı", ClampMin="0.1", ClampMax="50", UIMin="1", UIMax="10", EditCondition="bMesafeyeGoreGizle", ToolTip="Sis gücünü ayrıca çarpar. Varsayılan 4 değeri eski ayara göre sisi dört kat yoğunlaştırır."))
    float EkYogunlukCarpani = 4.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|2 - Görüş Mesafesi", meta=(DisplayName="Dikey Yoğunluk Kaybı", ClampMin="0.001", ClampMax="1", UIMin="0.001", UIMax="0.1", EditCondition="bMesafeyeGoreGizle", ToolTip="Kamera yüksekliğinde sisin incelmesini belirler. Uzağı tamamen gizlemek için 0.001 önerilir."))
    float MesafeModuDikeyYogunlukKaybi = 0.001f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|3 - Elle Ayarlar", meta=(DisplayName="Sis Başlangıç Mesafesi", ClampMin="0", UIMin="0", UIMax="20000", ForceUnits="cm", EditCondition="!bMesafeyeGoreGizle", ToolTip="Sis bu mesafeden sonra görünmeye başlar. 5000 cm = 50 metre."))
    float SisBaslangicMesafesi = 5000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|3 - Elle Ayarlar", meta=(DisplayName="Sis Kesme Mesafesi (0 Önerilir)", ClampMin="0", UIMin="0", UIMax="30000", ForceUnits="cm", EditCondition="!bMesafeyeGoreGizle", ToolTip="0 sisin uzağa doğru devam etmesini sağlar. Pozitif değer sis hesabını o mesafede tamamen keser; uzağı gizlemek için 0 bırakın."))
    float SisBitisMesafesi = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|3 - Elle Ayarlar", meta=(DisplayName="Sis Yoğunluğu", ClampMin="0", ClampMax="2", UIMin="0", UIMax="0.1", EditCondition="!bMesafeyeGoreGizle"))
    float SisYogunlugu = 0.02f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|3 - Yoğunluk", meta=(DisplayName="Yükseklik Dağılımı", ClampMin="0.001", ClampMax="2", UIMin="0.05", UIMax="1"))
    float YukseklikDagilimi = 0.2f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|3 - Yoğunluk", meta=(DisplayName="Maksimum Sis Opaklığı", ClampMin="0", ClampMax="1", UIMin="0", UIMax="1"))
    float MaksimumSisOpakligi = 0.85f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|4 - Renk", meta=(DisplayName="Sis Rengi"))
    FLinearColor SisRengi = FLinearColor(0.46f, 0.43f, 0.65f, 1.0f);

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Transient, Category="00 - MOBİL SİS AYARLARI|5 - Durum", meta=(DisplayName="Kontrol Edilen Mevcut Sis"))
    TObjectPtr<class UExponentialHeightFogComponent> HedefSisBileseni;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|4 - PERFORMANS CULLING", meta=(DisplayName="Mesafe Culling Etkin", ToolTip="Sis arkasındaki uygun meshleri gerçekten render dışı bırakır."))
    bool bMesafeCullingEtkin = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|4 - PERFORMANS CULLING", meta=(DisplayName="Render Mesafesi", ClampMin="10", ClampMax="2000", UIMin="50", UIMax="300", ForceUnits="m", EditCondition="bMesafeCullingEtkin", ToolTip="Kameradan bu mesafeyi geçen uygun meshler çizilmez."))
    float CullingMesafesiMetre = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|4 - PERFORMANS CULLING", meta=(DisplayName="Sis Güvenlik Payı", ClampMin="0", ClampMax="200", UIMin="0", UIMax="50", ForceUnits="m", EditCondition="bMesafeCullingEtkin", ToolTip="Meshlerin sisin içinde kaybolduktan sonra kapanması için render mesafesine eklenir."))
    float CullingGuvenlikPayiMetre = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|4 - PERFORMANS CULLING", meta=(DisplayName="Statik Meshleri Etkile", EditCondition="bMesafeCullingEtkin"))
    bool bStatikMeshleriCulla = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|4 - PERFORMANS CULLING", meta=(DisplayName="Hareketli/Skeletal Meshleri Etkile", EditCondition="bMesafeCullingEtkin", ToolTip="Karakterler otomatik hariç tutulur. Hareketli engelleri de sınırlamak için açılabilir."))
    bool bSkeletalMeshleriCulla = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|4 - PERFORMANS CULLING", meta=(DisplayName="Yeni Nesne Tarama Aralığı", ClampMin="0.1", ClampMax="10", UIMin="0.25", UIMax="3", ForceUnits="s", EditCondition="bMesafeCullingEtkin", ToolTip="Sonradan üretilen engel ve meshlerin culling ayarına alınma sıklığı."))
    float CullingTaramaAraligi = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - MOBİL SİS AYARLARI|4 - PERFORMANS CULLING", meta=(DisplayName="Culling Harici Etiketi", EditCondition="bMesafeCullingEtkin", ToolTip="Bu etikete sahip aktör veya bileşenlere culling uygulanmaz."))
    FName CullingHariciEtiketi = TEXT("CullingHarici");

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Transient, Category="00 - MOBİL SİS AYARLARI|5 - Durum", meta=(DisplayName="Culling Uygulanan Bileşen Sayısı"))
    int32 CullingUygulananBilesenSayisi = 0;

private:
    void AyarlariUygula();
    void CullingAyarlariUygula();
    bool CullingIcinUygunMu(class UPrimitiveComponent* Bilesen) const;
    UExponentialHeightFogComponent* MevcutSisiBul();
    FTimerHandle CullingTaramaZamanlayicisi;
    TMap<TWeakObjectPtr<UPrimitiveComponent>, float> OncekiCullingMesafeleri;
#if WITH_EDITOR
    void PIEKopyalarinaAktar();
#endif
};
