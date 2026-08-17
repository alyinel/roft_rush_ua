# Roft Koşucu Modu

Bu eklenti Game Animation Sample içindeki `SandboxCharacter_Mover` karakterini üç şeritli otomatik koşu sistemine bağlar. Hareket, karakteri doğrudan taşımak yerine Mover giriş sistemi üzerinden verildiği için Motion Matching, zıplama, traversal ve sprint animasyonları korunur.

## İlk çalıştırma

1. Unreal Editor açıksa kapatıp projeyi yeniden açın. Yeni C++ eklentisi yeniden başlatma sonrasında yüklenir.
2. Play düğmesine basın. Varsayılan ayarla karakter 0,75 saniye sonra otomatik koşmaya başlar.
3. `A` / `Sol Ok` ile sola, `D` / `Sağ Ok` ile sağa geçin.
4. `Space` mevcut zıplama ve traversal sistemini kullanır.

Eklenti, yönetici aktörü yerleştirilmemiş olsa da `Project Settings > Oyun > Koşucu Modu` altındaki varsayılan ayarlarla otomatik çalışır.

## Seviyeye özel Details ayarları

Place Actors panelinde `All Classes` altında `Koşucu Modu Yöneticisi` aratıp seviyeye bırakın. Bu aktörün Türkçe Details değerleri, Project Settings değerlerinin yerine kullanılır.

Önemli ayar grupları:

- `Genel`: sistemi açma, otomatik başlatma ve başlangıç gecikmesi.
- `Hız`: metreye göre hız seviyeleri. Karakter hızını yalnızca her satırdaki `Hedef Hız` belirler.
- `Üç Şerit`: görünmez sol/orta/sağ konumları için şerit aralığı, geçiş süresi ve geçiş hızı. Eklenti yol mesh'i veya collision üretmez; kendi zemininizi kullanırsınız.
- `Kontroller`: sol/sağ ana ve alternatif tuşlar.
- `Zıplama`: Mover zıplama yukarı hızı ve kullanılan tuş bilgisi.
- `Gelişmiş`: başlangıç yönünü kilitleme ve mesafe ölçüm davranışı.

## Varsayılan hız planı

| Başlangıç | Hedef hız | Durum | Geçiş |
|---:|---:|---|---:|
| 0 m | 450 cm/s | Yürüme | 0,5 sn |
| 200 m | 600 cm/s | Normal Koşu | 2 sn |
| 500 m | 750 cm/s | Sprint | 2 sn |
| 1000 m | 850 cm/s | Sprint | 2 sn |
| 1500 m | 950 cm/s | Sprint | 2 sn |

Son seviyeden sonra her 100 metrede 25 cm/s eklenebilir. Dizide yeni satırlar ekleyerek bütün eşikler seviyeye özel değiştirilebilir.

## Blueprint API

Dinamik eklenen `Koşucu Modu Bileşeni` şu fonksiyonları sunar:

- `Koşuyu Başlat`
- `Koşuyu Durdur`
- `Koşuyu Sıfırla`
- `Sol Şeride Geç`
- `Sağ Şeride Geç`
- `Belirtilen Şeride Geç`

Mobil kaydırma veya UI butonları bu şerit fonksiyonlarına bağlanabilir. `Gidilen Metre`, `Güncel Hız`, `Hedef Hız`, `Güncel Şerit`, `Güncel Hız Seviyesi` ve `Animasyon Durumu` çalışma sırasında okunabilir.

## Engel yöneticisi

Place Actors > All Classes içinden `Engel Yöneticisi` aktörünü seviyeye bırakın. `Metreye Göre Engel Bölgeleri` dizisine örneğin `0-500`, `500-1500` ve `1500-0 (sonsuz)` bölgelerini ekleyin. Her bölgenin `Bu Mesafede Çıkabilecek Engeller` dizisine Static Mesh'leri sürükleyin.

Yönetici ilk oluşturulduğunda bu üç bölge ve her bölgede bir boş mesh satırı hazır gelir. Bölge satırının solundaki oku, ardından `Bu Mesafede Çıkabilecek Engeller` satırını açarak mesh'e özel Türkçe ayarlara ulaşılır. `+` düğmesi yeni bölge veya yeni mesh ayarı ekler.

- Seçilme Ağırlığı, bir mesh'in diğerlerine göre görülme sıklığıdır.
- Sol/Orta/Sağ seçenekleri mesh'in izin verilen şeritlerini belirler.
- Konum Ofseti ve Rotasyon mesh pivotunu şeride göre düzeltir; rastgele sapmalar her üretimde çeşitlilik verir.
- Satır aralığı ve boş satır ihtimali yoğunluğu ayarlar.
- Bir satırda en fazla iki engel üretilir; üç şerit hiçbir zaman tamamen kapatılmaz.
- Geride kalan mesh bileşenleri yok edilmez, havuzda saklanıp ileride tekrar kullanılır.
- `Engelleri Otomatik Zemine Oturt` açıkken sistem engelin altında zemini tarar ve mesh'in en alt noktasını zemine yerleştirir. Mesh'e özel `Konum Ofseti Z` bu noktadan sonra ek yükseklik/düzeltme olarak uygulanır.
- `Başlangıç Güvenli Alanı` varsayılan 35 metredir; `İlk Engel Metresi` daha düşük girilse bile başlangıçta engel oluşmaz. `Yalnızca Koşu Başlayınca Engel Üret` açıkken ana menü sırasında engel havuzu hazırlanmaz.

## Puan yöneticisi

Place Actors içinden `Puan Yöneticisi` aktörünü haritaya bırakın. Hazır gelen metre bölgelerinde puan mesh'i, değeri, dönüş hızı, ölçeği, toplama yarıçapı ve izin verilen şeritler ayarlanır. Her bölge düz sıra, yükselen eğim, alçalan eğim, zıplama yayı veya rastgele dizilim kullanabilir. `Puanları Altındaki Yüzeye Göre Yerleştir` açık olduğunda puanlar zeminin, engelin veya platformun üst yüzeyini takip eder. `Puan Toplandı` olayı HUD/ses/efekt sistemlerine bağlanabilir; güncel değer `Toplam Puan` alanındadır.

`Başlangıç Güvenli Alanı` varsayılan 20 metredir. İlk puan mesafesi daha düşük girilse bile bu alan boş kalır. `Yalnızca Koşu Başlayınca Puan Üret` açıkken ana menü sırasında puan dizileri oluşturulmaz.

## Ana menü ve karakter vitrini

Ana menü oyun başladığında otomatik oluşturulur; Level'a kamera, Target Point veya yönetici koymak zorunlu değildir. Sistem mevcut oyuncunun mesh ve animasyon sınıfını varsayılan vitrin karakteri yapar, kamerayı karakterin önüne kurar ve Play basılana kadar otomatik koşuyu kilitler. Özel tasarım istendiğinde Level'a `Ana Menü Yöneticisi` konup kamera, gösterim noktası, karakter listesi, yazılar ve renkler Details üzerinden ezilebilir. Hazır arayüz sağ/sol seçim, karakter adı, Oyna ve alt menü yer tutucularını gösterir.

Menü karakteri normal Level kameralarında çizilmez. Yalnızca `SceneCapture2D` tarafından şeffaf bir Render Target'a alınır ve ana menü UI'ının ortasında gösterilir. Haritadaki `Menü Kamerası` yalnızca gerçek arka planı çeker. Play sırasında karakter UI katmanı kapanır ve arka plan kamerası oyuncu kamerasına yumuşak geçer.
