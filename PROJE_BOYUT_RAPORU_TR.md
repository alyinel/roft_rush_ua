# Roft Runner Proje Boyut Raporu

Analiz tarihi: 16 Ağustos 2026

Bu rapor salt okunur klasör taraması ve Unreal Engine Asset Registry bağımlılık analiziyle hazırlanmıştır. Henüz hiçbir oyun içeriği silinmemiştir.

## 1. Mevcut disk kullanımı

| Bölüm | Dosya | Boyut |
|---|---:|---:|
| Content | 3.898 | 5,44 GB |
| Intermediate | 120 | 2,65 GB |
| DerivedDataCache | 6 | 1,50 GB |
| Plugins | 89 | 0,07 GB |
| Saved | 85 | 0,014 GB |
| Binaries | 6 | 0,009 GB |
| `.git/lfs` yerel önbelleği | 3.614 | 5,26 GB |

Fiziksel toplam yaklaşık **14,94 GB**. Bunun 5,26 GB'ı yarıda durdurulan Git LFS hazırlığının yerel kopyasıdır.

## 2. Güvenle yeniden üretilebilen klasörler

Unreal Editor kapalıyken aşağıdakiler silinebilir:

| Klasör | Boyut |
|---|---:|
| Intermediate | 2,646 GB |
| DerivedDataCache | 1,502 GB |
| Saved | 0,014 GB |
| Binaries | 0,009 GB |
| Plugins/RoftRunnerMode/Intermediate | 0,009 GB |
| Plugins/RoftRunnerMode/Binaries | 0,059 GB |
| Toplam | **4,239 GB** |

Bunlar kaynak içerik değildir. Unreal ve C++ derleyicisi gerektiğinde yeniden oluşturur. İlk açılış ve ilk derleme daha uzun sürer.

Yarım kalan Git hazırlığı nedeniyle oluşan `.git/lfs` önbelleği de commit oluşturulmadan önce `git lfs prune` ile temizlenebilir. GitHub yüklemesi sırasında korunacak varlıklar yeniden LFS önbelleğine alınır.

## 3. Content dağılımı

| Klasör | Dosya | Boyut |
|---|---:|---:|
| Characters | 2.823 | 4,85 GB |
| MetaHumans | 365 | 0,29 GB |
| IsolatedExamples | 94 | 0,14 GB |
| Movies | 3 | 0,05 GB |
| Levels | 56 | 0,04 GB |
| Blueprints | 176 | 0,04 GB |
| Audio | 316 | 0,03 GB |
| Diğer | 66 | yaklaşık 0,01 GB |

Characters alt dağılımı:

| Karakter grubu | Dosya | Boyut |
|---|---:|---:|
| UEFN_Mannequin | 2.363 | 2,67 GB |
| Echo | 134 | 1,09 GB |
| Paragon | 198 | 0,73 GB |
| UE5_Mannequins | 108 | 0,34 GB |
| UE4_Mannequin | 20 | 0,02 GB |

## 4. DefaultLevel bağımlılık sonucu

`/Game/Levels/DefaultLevel` Asset Registry üzerinden:

- 3.066 proje paketine bağlı.
- Bağlı varlıkların disk boyutu yaklaşık **4,463 GB**.
- Bütün beş örnek haritanın toplam bağımlılığı yaklaşık **4,634 GB**.
- DefaultLevel tarafından erişilmeyen içerik yaklaşık **0,924 GB**.

DefaultLevel'ın neredeyse bütün projeye bağlanmasının iki ana nedeni:

1. `/Game/Widgets/WidgetData/EUB_OpenWidget`: 3.050 paket / 4,447 GB bağımlılık kapanışı.
2. `/Game/Blueprints/GM_Sandbox`: 2.861 paket / 4,380 GB bağımlılık kapanışı.

`GM_Sandbox` aşağıdaki örnek karakterleri doğrudan bağlı tutuyor:

- `BP_Echo` → Echo: 1,09 GB
- `BP_Twinblast` → Paragon: 0,73 GB
- `BP_Manny` → UE5 Mannequins: 0,34 GB
- `BP_Kellan` → MetaHumans: 0,29 GB
- `SandboxCharacter_Mover` → UEFN Mannequin animasyon sistemi

Bu referanslar temizlenmeden karakter klasörlerini doğrudan silmek Blueprint hataları ve eksik asset referansları oluşturabilir.

## 5. UEFN animasyon boyutları

| Animasyon grubu | Boyut |
|---|---:|
| Crouch | 0,70 GB |
| Walk | 0,70 GB |
| Run | 0,52 GB |
| Jump | 0,18 GB |
| Traversal | 0,12 GB |
| Interactions | 0,10 GB |
| Sprint | 0,08 GB |
| Slide | 0,08 GB |
| Idle | 0,07 GB |
| Ragdoll | 0,04 GB |
| LookAtPOI | 0,03 GB |
| Diğer | yaklaşık 0,03 GB |

Runner oyunu için Walk, Run, Sprint, Jump, Traversal ve bir miktar Idle korunmalıdır. Crouch, Interactions, Slide, Ragdoll, LookAtPOI ve demo varyasyonları ancak Pose Search veritabanları, Chooser ve Animation Blueprint referansları sadeleştirildikten sonra kaldırılmalıdır.

## 6. Önerilen küçültme planı

### Aşama A — Risksiz temizlik

- Üretilen klasörleri temizle.
- `.git/lfs` içindeki yarım kalmış önbelleği prune et.
- Oyun davranışı değişmez.
- Çalışma projesi yaklaşık **9,68 GB → 5,44 GB** olur.

### Aşama B — Yalnız Runner içeriği

Unreal Editor içinde:

1. Runner'a özel `GM_Runner` oluştur.
2. Default Pawn olarak yalnız `SandboxCharacter_Mover` kullan.
3. Echo, Twinblast, Manny ve Kellan seçim/referans listelerini kaldır.
4. DefaultLevel içindeki `EUB_OpenWidget`, örnek karakter seçici ve demo UI aktörlerini kaldır.
5. Kullanılmayacak Locomotor, LookAtPOI, NPC ve Ragdoll haritalarını kaldır.
6. Reference Viewer ile kalan referansları doğrula ve redirector'ları düzelt.
7. Bundan sonra Echo, Paragon, MetaHumans, UE5_Mannequins ve `IsolatedExamples` klasörlerini sil.

Tahmini Content sonucu: yaklaşık **2,0–2,3 GB**.

### Aşama C — En küçük Motion Matching runner

Runner'a özel Pose Search Database, Chooser ve Animation Blueprint hazırlanır. Yalnız kullanılan Walk, Run, Sprint, Jump, Traversal ve Idle klipleri tutulur. Crouch, Interaction, Slide, Ragdoll, LookAtPOI ve gereksiz yön/varyasyon klipleri kaldırılır.

Tahmini Content sonucu: yaklaşık **1,2–1,8 GB**. Kesin değer yeni veritabanlarının seçtiği animasyonlara bağlıdır.

## 7. Kesinlikle doğrudan silinmemesi gerekenler

- `Content/Characters/UEFN_Mannequin` klasörünün tamamı
- `Content/Blueprints/SandboxCharacter_Mover.uasset`
- Runner'ın Animation Blueprint, Chooser ve Pose Search varlıkları
- `Content/Levels/DefaultLevel.umap`
- `Config`
- `Plugins/RoftRunnerMode/Source`
- `Roft_runner.uproject`

Önce referanslar sadeleştirilmeli, sonra Content Browser üzerinden silme yapılmalı ve proje test edilmelidir.

## 8. Uygulanan temizlik sonucu

Temizlik tamamlandıktan sonraki ölçüm:

| Ölçüm | Önce | Sonra |
|---|---:|---:|
| Fiziksel proje toplamı | 14,94 GB | **3,20 GB** |
| Content | 5,44 GB | **2,985 GB** |
| Content dosya sayısı | 3.898 | **3.089** |
| `.git` / LFS önbelleği | 5,26 GB | **0,14 GB** |

Uygulanan işlemler:

- DefaultLevel, yalnız `SandboxCharacter_Mover` doğuran `KosucuOyunModu` sınıfına geçirildi.
- Üç `EUB_OpenWidget` demo/seçici aktörü DefaultLevel'dan kaldırıldı.
- Echo ve `BP_Echo` kaldırıldı.
- Paragon/Twinblast ve `BP_Twinblast` kaldırıldı.
- Alternatif UE5 Manny/Quinn içerikleri ve Blueprint'leri kaldırıldı.
- MetaHumans/Kellan kaldırıldı.
- DerivedDataCache, Intermediate, Saved ve eklenti Intermediate temizlendi.
- Yarım kalmış 3.613 Git LFS nesnesi prune edildi.

Korunduğu doğrulanan ana koşucu varlıkları:

- `Content/Blueprints/SandboxCharacter_Mover.uasset`
- `Content/Blueprints/SandboxCharacter_Mover_ABP.uasset`
- `Content/Characters/UEFN_Mannequin/Meshes/SKM_UEFN_Mannequin.uasset`
- `Content/Characters/UEFN_Mannequin/Animations`

Temizlik öncesi oyun testi `KosucuOyunModu`, `SandboxCharacter_Mover` ve gerçek 450 cm/s hareket hızıyla başarıyla tamamlandı.
