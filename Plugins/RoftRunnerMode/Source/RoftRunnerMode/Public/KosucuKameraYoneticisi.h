#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraModifier.h"
#include "GameFramework/Actor.h"
#include "KosucuKameraYoneticisi.generated.h"

class AKosucuKameraYoneticisi;

/** Mevcut oyuncu kamerasının hesapladığı son görüntüyü düzenler; ViewTarget değiştirmez. */
UCLASS(NotBlueprintable)
class ROFTRUNNERMODE_API UKosucuKameraDuzenleyici : public UCameraModifier
{
    GENERATED_BODY()

public:
    virtual bool ModifyCamera(float DeltaTime, FMinimalViewInfo& InOutPOV) override;
    TWeakObjectPtr<AKosucuKameraYoneticisi> Yonetici;
};

/** PlayerCameraManager üzerine modifier kurar; kendisi kamera veya ViewTarget değildir. */
UCLASS(DisplayName="Koşucu Kamera Yöneticisi")
class ROFTRUNNERMODE_API AKosucuKameraYoneticisi : public AActor
{
    GENERATED_BODY()

public:
    AKosucuKameraYoneticisi();
    virtual void Tick(float DeltaSeconds) override;
    void KameraGoruntusunuDuzenle(float DeltaTime, FMinimalViewInfo& InOutPOV) const;
    void KameraGecisiniBaslat(float GecisSuresi);
#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - KOŞUCU KAMERA AYARLARI|1 - Genel", meta=(DisplayName="Kamera Ayarlarını Etkinleştir"))
    bool bKameraAyarlariniEtkinlestir = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - KOŞUCU KAMERA AYARLARI|1 - Genel", meta=(DisplayName="Karakteri Otomatik Ortala"))
    bool bKarakteriOtomatikOrtala = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - KOŞUCU KAMERA AYARLARI|1 - Genel", meta=(DisplayName="Şerit Değişiminde Oyuncuyu Takip Et", ToolTip="Kamera karakterle birlikte sağa ve sola gider."))
    bool bSeritDegisimindeOyuncuyuTakipEt = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - KOŞUCU KAMERA AYARLARI|1 - Genel", meta=(DisplayName="Menüden Oyuna Kamera Geçiş Süresi", ClampMin="0.05", UIMin="0.25", UIMax="5.0", ForceUnits="s"))
    float MenudenOyunaKameraGecisSuresi = 1.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - KOŞUCU KAMERA AYARLARI|2 - Konum", meta=(DisplayName="Sağ-Sol Takip Yumuşaklığı", ClampMin="0.1", UIMin="1.0", UIMax="30.0"))
    float SagSolTakipYumusakligi = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - KOŞUCU KAMERA AYARLARI|2 - Konum", meta=(DisplayName="Karakterden Uzaklık", ClampMin="50.0", ForceUnits="cm"))
    float KarakterdenUzaklik = 500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - KOŞUCU KAMERA AYARLARI|2 - Konum", meta=(DisplayName="Kamera Yüksekliği", ForceUnits="cm"))
    float KameraYuksekligi = 180.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - KOŞUCU KAMERA AYARLARI|2 - Konum", meta=(DisplayName="Sağa / Sola Kaydırma", ForceUnits="cm", ToolTip="0 karakteri yatayda ortalar. Pozitif değer sağa, negatif değer sola kaydırır."))
    float SagaSolaKaydirma = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - KOŞUCU KAMERA AYARLARI|3 - Bakış", meta=(DisplayName="Bakış Hedefi Yüksekliği", ForceUnits="cm"))
    float BakisHedefiYuksekligi = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - KOŞUCU KAMERA AYARLARI|3 - Bakış", meta=(DisplayName="Ek Kamera Rotasyonu"))
    FRotator EkKameraRotasyonu = FRotator::ZeroRotator;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - KOŞUCU KAMERA AYARLARI|4 - Görüş", meta=(DisplayName="Görüş Açısı (FOV)", ClampMin="20.0", ClampMax="120.0", UIMin="30.0", UIMax="100.0"))
    float GorusAcisi = 70.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="00 - KOŞUCU KAMERA AYARLARI|5 - Canlı Düzenleme", meta=(DisplayName="PIE Sırasında Anında Uygula", ToolTip="Play sırasında bu aktörün PIE kopyasını seçip değerleri değiştirdiğinizde kameraya anında uygulanır."))
    bool bPIESirasindaAnindaUygula = true;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="00 - KOŞUCU KAMERA AYARLARI|6 - Durum", meta=(DisplayName="Canlı Kamera Modifier Aktif"))
    bool bCanliKameraModifierAktif = false;

private:
    friend class UKosucuKameraDuzenleyici;
    void ModifieriDogrula();
    void KosuHattiReferansiniSifirla();

    mutable bool bKosuHattiReferansiAlindi = false;
    mutable FVector KosuHattiBaslangici = FVector::ZeroVector;
    mutable FVector KosuHattiIleriYonu = FVector::ForwardVector;
    mutable FVector KosuHattiSagYonu = FVector::RightVector;
    mutable FVector YumusaltilmisTakipKonumu = FVector::ZeroVector;
    mutable bool bKameraGecisiAktif = false;
    mutable float KameraGecisiGecenSure = 0.0f;
    mutable float KameraGecisiToplamSure = 1.25f;
    mutable FMinimalViewInfo KameraGecisiBaslangicGoruntusu;

    UPROPERTY(Transient)
    TObjectPtr<UKosucuKameraDuzenleyici> KameraDuzenleyici = nullptr;
#if WITH_EDITOR
    void PIEKopyalarinaAktar();
#endif
};
