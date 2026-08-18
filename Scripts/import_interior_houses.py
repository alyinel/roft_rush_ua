import unreal

MAIN_LEVEL = "/Game/Levels/DefaultLevel"
BACKUP_LEVEL = "/Game/Levels/DefaultLevel_Backup_BeforeInteriors"
IMPORT_FOLDER = "/Game/Levels/ImportedInteriors"

# Evler ana koşu sahnesinin Y+ tarafında, yan yana tek sıra halinde durur.
# Z farkı, kaynak evlerin en alt katını ana haritanın Z=0 zeminine getirir.
HOUSES = [
    ("/Game/Isometric-Interiors/Maps/Map_1", IMPORT_FOLDER + "/Ev_1", unreal.Vector(-3300.0, 12000.0, 856.0)),
    ("/Game/Isometric-Interiors/Maps/Map_2", IMPORT_FOLDER + "/Ev_2", unreal.Vector(-1700.0, 12000.0, 856.0)),
    ("/Game/Isometric-Interiors/Maps/Map_3", IMPORT_FOLDER + "/Ev_3", unreal.Vector(-100.0, 12000.0, 856.0)),
    ("/Game/Isometric-Interiors/Maps/Map_4", IMPORT_FOLDER + "/Ev_4", unreal.Vector(1500.0, 12000.0, 856.0)),
    ("/Game/Isometric-Interiors/Maps/Map_5", IMPORT_FOLDER + "/Ev_5_Buyuk", unreal.Vector(4400.0, 12000.0, 1626.2)),
]

# Bunlar kaynak tanıtım sahnesine ait global aktörlerdir. Mobilyalar, duvarlar,
# dekorlar ve odaların kendi Point/Rect ışıkları korunur.
REMOVE_CLASSES = {
    "BP_Sky_Sphere_C",
    "CameraActor",
    "CineCameraActor",
    "DirectionalLight",
    "InstancedFoliageActor",
    "LightmassImportanceVolume",
    "PostProcessVolume",
    "SkyLight",
}

assets = unreal.EditorAssetLibrary
level_subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
actor_subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
editor_subsystem = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem)


def require(condition, message):
    if not condition:
        raise RuntimeError(message)


require(assets.does_asset_exist(MAIN_LEVEL), "Ana seviye bulunamadi: " + MAIN_LEVEL)

# Kullanıcının mevcut seviyesini geri döndürülebilir biçimde sakla.
if not assets.does_asset_exist(BACKUP_LEVEL):
    require(assets.duplicate_asset(MAIN_LEVEL, BACKUP_LEVEL), "Ana seviye yedegi olusturulamadi")
    require(assets.save_asset(BACKUP_LEVEL, only_if_is_dirty=False), "Ana seviye yedegi kaydedilemedi")
    unreal.log_warning("ROOM_IMPORT BACKUP_CREATED " + BACKUP_LEVEL)
else:
    unreal.log_warning("ROOM_IMPORT BACKUP_ALREADY_EXISTS " + BACKUP_LEVEL)

# Kaynakların temizlenmiş, bağımsız kopyalarını üret.
for source, destination, _location in HOUSES:
    require(assets.does_asset_exist(source), "Kaynak ev bulunamadi: " + source)
    if not assets.does_asset_exist(destination):
        require(assets.duplicate_asset(source, destination), "Ev kopyalanamadi: " + destination)

    require(level_subsystem.load_level(destination), "Temizlenecek ev yuklenemedi: " + destination)
    removed = 0
    for actor in list(actor_subsystem.get_all_level_actors()):
        if actor.get_class().get_name() in REMOVE_CLASSES:
            if actor_subsystem.destroy_actor(actor):
                removed += 1
    require(level_subsystem.save_current_level(), "Temiz ev kaydedilemedi: " + destination)
    unreal.log_warning("ROOM_IMPORT CLEANED {} REMOVED={}".format(destination, removed))

# Temiz evleri ana seviyeye Always Loaded alt seviyeler olarak ekle. Böylece oda
# içindeki yüzlerce aktörün kendi göreli konumu ve rotasyonu bire bir korunur.
require(level_subsystem.load_level(MAIN_LEVEL), "Ana seviye yuklenemedi")
world = editor_subsystem.get_editor_world()
require(world is not None, "Editor dunyasi alinamadi")

added = 0
for _source, destination, location in HOUSES:
    transform = unreal.Transform(
        location=location,
        rotation=unreal.Rotator(0.0, 0.0, 0.0),
        scale=unreal.Vector(1.0, 1.0, 1.0),
    )
    streaming = unreal.EditorLevelUtils.add_level_to_world_with_transform(
        world,
        destination,
        unreal.LevelStreamingAlwaysLoaded,
        transform,
    )
    require(streaming is not None, "Ev ana seviyeye eklenemedi: " + destination)
    added += 1
    unreal.log_warning("ROOM_IMPORT ADDED {} AT ({:.1f},{:.1f},{:.1f})".format(
        destination, location.x, location.y, location.z
    ))

require(level_subsystem.save_current_level(), "Ana seviye kaydedilemedi")
require(assets.save_asset(MAIN_LEVEL, only_if_is_dirty=False), "Ana seviye asseti kaydedilemedi")
unreal.log_warning("ROOM_IMPORT SUCCESS ADDED={} TOTAL={}".format(added, len(HOUSES)))
