import unreal

MAIN_LEVEL = "/Game/Levels/DefaultLevel"
BACKUP_LEVEL = "/Game/Levels/DefaultLevel_Backup_WithAltSeviyeler"
IMPORTED_MARKER = "/Game/Levels/ImportedInteriors/"

assets = unreal.EditorAssetLibrary
level_subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
actor_subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
editor_subsystem = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem)


def require(condition, message):
    if not condition:
        raise RuntimeError(message)


require(assets.does_asset_exist(MAIN_LEVEL), "Ana seviye bulunamadi")
if not assets.does_asset_exist(BACKUP_LEVEL):
    require(assets.duplicate_asset(MAIN_LEVEL, BACKUP_LEVEL), "Alt seviyeli yedek olusturulamadi")
    require(assets.save_asset(BACKUP_LEVEL, only_if_is_dirty=False), "Alt seviyeli yedek kaydedilemedi")
    unreal.log_warning("ROOM_FLATTEN BACKUP_CREATED " + BACKUP_LEVEL)

require(level_subsystem.load_level(MAIN_LEVEL), "DefaultLevel yuklenemedi")
world = editor_subsystem.get_editor_world()
require(world is not None, "Editor dunyasi alinamadi")

levels = list(unreal.EditorLevelUtils.get_levels(world))
imported_levels = [level for level in levels if IMPORTED_MARKER in level.get_path_name()]
require(len(imported_levels) == 5, "Beklenen 5 alt seviye yerine {} bulundu".format(len(imported_levels)))

# Kopyaların Persistent Level içinde oluşmasını sağla.
require(level_subsystem.set_current_level_by_name("DefaultLevel"), "Persistent level aktif yapilamadi")
persistent_level = level_subsystem.get_current_level()
require(persistent_level is not None, "Aktif persistent level alinamadi")
require(IMPORTED_MARKER not in persistent_level.get_path_name(), "Yanlis seviye aktif durumda")

total_source = 0
total_moved = 0
for imported_level in imported_levels:
    source_actors = []
    for actor in actor_subsystem.get_all_level_actors():
        try:
            if actor.get_level() == imported_level:
                source_actors.append(actor)
        except Exception:
            pass

    source_count = len(source_actors)
    total_source += source_count
    actor_subsystem.set_selected_level_actors(source_actors)

    # Unreal Editor'ün kendi güvenli "Move Selected Actors to Current Level"
    # komutunu kullan. Bu yol aktör referanslarını ve dünya transformlarını korur.
    unreal.SystemLibrary.execute_console_command(world, "ACTOR MOVETOCURRENT")

    remaining = 0
    for actor in actor_subsystem.get_all_level_actors():
        try:
            if actor.get_level() == imported_level:
                remaining += 1
        except Exception:
            pass
    require(remaining == 0, "Alt seviyede {} aktor kaldi: {}".format(remaining, imported_level.get_path_name()))
    total_moved += source_count
    unreal.log_warning("ROOM_FLATTEN MOVED LEVEL={} ACTORS={}".format(imported_level.get_path_name(), source_count))

# Kopyalar doğrulandıktan sonra alt seviye bağlantılarını ana haritadan kaldır.
removed = 0
for imported_level in imported_levels:
    if unreal.EditorLevelUtils.remove_level_from_world(imported_level, True, True):
        removed += 1

require(removed == len(imported_levels), "Tum alt seviyeler kaldirilamadi: {} / {}".format(removed, len(imported_levels)))
require(level_subsystem.save_current_level(), "DefaultLevel kaydedilemedi")
require(assets.save_asset(MAIN_LEVEL, only_if_is_dirty=False), "DefaultLevel asseti kaydedilemedi")

unreal.log_warning(
    "ROOM_FLATTEN SUCCESS SOURCE_ACTORS={} MOVED={} REMOVED_LEVELS={}".format(
        total_source, total_moved, removed
    )
)
