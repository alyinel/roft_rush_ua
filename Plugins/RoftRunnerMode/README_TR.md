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
