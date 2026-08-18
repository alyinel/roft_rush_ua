import unreal

level_subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
actor_subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

for map_path in ["/Game/Levels/ImportedInteriors/Ev_1", "/Game/Levels/ImportedInteriors/Ev_5_Buyuk"]:
    level_subsystem.load_level(map_path)
    buckets = {}
    for actor in actor_subsystem.get_all_level_actors():
        z = actor.get_actor_location().z
        bucket = int(round(z / 100.0) * 100)
        buckets[bucket] = buckets.get(bucket, 0) + 1
    unreal.log_warning("ROOM_HEIGHT {} {}".format(map_path, sorted(buckets.items())))
