import unreal

level_sub = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
actor_sub = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
editor_sub = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem)

if not level_sub.load_level("/Game/Levels/DefaultLevel"):
    raise RuntimeError("DefaultLevel yuklenemedi")

world = editor_sub.get_editor_world()
levels = list(unreal.EditorLevelUtils.get_levels(world))
actors = actor_sub.get_all_level_actors()
imported = [level.get_path_name() for level in levels if "/ImportedInteriors/" in level.get_path_name()]

if len(levels) != 1 or imported:
    raise RuntimeError("Alt seviye kaldi: levels={} imported={}".format(len(levels), imported))
if len(actors) < 1000:
    raise RuntimeError("Aktor sayisi beklenenden az: {}".format(len(actors)))

unreal.log_warning("ROOM_VERIFY SUCCESS LEVELS={} ACTORS={} IMPORTED={}".format(len(levels), len(actors), len(imported)))
