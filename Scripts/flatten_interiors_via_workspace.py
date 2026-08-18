import unreal

MAIN = "/Game/Levels/DefaultLevel"
WORK = "/Game/Levels/DefaultLevel_DuzlestirmeCalisma"
WRAPPER = "/Game/Levels/Duzlestirme_GeciciSahne"
ARCHIVE = "/Game/Levels/DefaultLevel_AltSeviyeli_Arsiv"
MARKER = "/Game/Levels/ImportedInteriors/"

HOUSES = [
    ("/Game/Levels/ImportedInteriors/Ev_1", unreal.Vector(-3300.0, 12000.0, 856.0)),
    ("/Game/Levels/ImportedInteriors/Ev_2", unreal.Vector(-1700.0, 12000.0, 856.0)),
    ("/Game/Levels/ImportedInteriors/Ev_3", unreal.Vector(-100.0, 12000.0, 856.0)),
    ("/Game/Levels/ImportedInteriors/Ev_4", unreal.Vector(1500.0, 12000.0, 856.0)),
    ("/Game/Levels/ImportedInteriors/Ev_5_Buyuk", unreal.Vector(4400.0, 12000.0, 1626.2)),
]

assets = unreal.EditorAssetLibrary
level_sub = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
actor_sub = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
editor_sub = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem)


def require(value, message):
    if not value:
        raise RuntimeError(message)


require(assets.does_asset_exist(MAIN), "DefaultLevel bulunamadi")
require(not assets.does_asset_exist(WORK), "Calisma haritasi zaten var; guvenlik icin durduruldu")
require(not assets.does_asset_exist(WRAPPER), "Gecici sahne zaten var; guvenlik icin durduruldu")
require(not assets.does_asset_exist(ARCHIVE), "Arsiv hedefi zaten var; guvenlik icin durduruldu")

# Güncel ana haritanın birebir kopyasını oluştur, yalnızca onun alt seviye
# bağlantılarını kaldır. Böylece kullanıcının son değişiklikleri korunur.
require(assets.duplicate_asset(MAIN, WORK), "Calisma kopyasi olusturulamadi")
require(level_sub.load_level(WORK), "Calisma kopyasi yuklenemedi")
world = editor_sub.get_editor_world()
for level in list(unreal.EditorLevelUtils.get_levels(world)):
    if MARKER in level.get_path_name():
        require(unreal.EditorLevelUtils.remove_level_from_world(level, True, True), "Calisma kopyasindan alt seviye kaldirilamadi")
require(level_sub.save_current_level(), "Temiz calisma kopyasi kaydedilemedi")

# Boş bir geçici dünya; düz hedef harita ile ev haritalarını aynı dünyada
# streaming level olarak yükleyerek Unreal'ın resmi taşıma API'sini kullanır.
require(level_sub.new_level(WRAPPER, False), "Gecici sahne olusturulamadi")
world = editor_sub.get_editor_world()
identity = unreal.Transform(
    location=unreal.Vector(0.0, 0.0, 0.0),
    rotation=unreal.Rotator(0.0, 0.0, 0.0),
    scale=unreal.Vector(1.0, 1.0, 1.0),
)
target_streaming = unreal.EditorLevelUtils.add_level_to_world_with_transform(
    world, WORK, unreal.LevelStreamingAlwaysLoaded, identity
)
require(target_streaming is not None, "Hedef harita gecici sahneye eklenemedi")

house_streamings = []
for house_path, location in HOUSES:
    transform = unreal.Transform(
        location=location,
        rotation=unreal.Rotator(0.0, 0.0, 0.0),
        scale=unreal.Vector(1.0, 1.0, 1.0),
    )
    streaming = unreal.EditorLevelUtils.add_level_to_world_with_transform(
        world, house_path, unreal.LevelStreamingAlwaysLoaded, transform
    )
    require(streaming is not None, "Ev yuklenemedi: " + house_path)
    house_streamings.append(streaming)

total_moved = 0
for streaming in house_streamings:
    loaded = streaming.get_loaded_level()
    require(loaded is not None, "Ev alt seviyesi yuklenmedi")
    actors = []
    for actor in actor_sub.get_all_level_actors():
        try:
            if actor.get_level() == loaded:
                actors.append(actor)
        except Exception:
            pass
    moved = unreal.EditorLevelUtils.move_actors_to_level(actors, target_streaming, False, False)
    require(moved == len(actors), "Aktorlere ait tasima eksik: {} / {}".format(moved, len(actors)))
    total_moved += moved
    unreal.log_warning("ROOM_FLATTEN_V2 MOVED {} ACTORS={}".format(loaded.get_path_name(), moved))

require(assets.save_asset(WORK, only_if_is_dirty=False), "Duzlestirilmis harita kaydedilemedi")

# Paketleri yeniden adlandırmadan önce nötr bir kaynak haritayı yükle.
require(level_sub.load_level("/Game/Isometric-Interiors/Maps/Map_1"), "Notr harita yuklenemedi")
require(assets.rename_asset(MAIN, ARCHIVE), "Alt seviyeli DefaultLevel arsivlenemedi")
require(assets.rename_asset(WORK, MAIN), "Duzlestirilmis harita DefaultLevel yapilamadi")

# Son kontrol: yeni DefaultLevel'da imported streaming level kalmamalı ve ev
# aktörleri Persistent Level içinde görünmelidir.
require(level_sub.load_level(MAIN), "Yeni DefaultLevel yuklenemedi")
world = editor_sub.get_editor_world()
levels = list(unreal.EditorLevelUtils.get_levels(world))
require(not any(MARKER in level.get_path_name() for level in levels), "Yeni DefaultLevel hala alt seviye iceriyor")
actor_count = len(actor_sub.get_all_level_actors())
require(actor_count >= 900, "Yeni DefaultLevel aktor sayisi beklenenden az: {}".format(actor_count))
require(level_sub.save_current_level(), "Yeni DefaultLevel son kez kaydedilemedi")

if assets.does_asset_exist(WRAPPER):
    assets.delete_asset(WRAPPER)

unreal.log_warning("ROOM_FLATTEN_V2 SUCCESS MOVED={} FINAL_ACTORS={}".format(total_moved, actor_count))
