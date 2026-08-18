import unreal

MAPS = [
    "/Game/Levels/ImportedInteriors/Ev_1",
    "/Game/Levels/ImportedInteriors/Ev_2",
    "/Game/Levels/ImportedInteriors/Ev_3",
    "/Game/Levels/ImportedInteriors/Ev_4",
    "/Game/Levels/ImportedInteriors/Ev_5_Buyuk",
]

level_subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
actor_subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

for map_path in MAPS:
    if not level_subsystem.load_level(map_path):
        unreal.log_error("ROOM_FOLDER LOAD_FAILED " + map_path)
        continue
    folders = {}
    samples = {}
    for actor in actor_subsystem.get_all_level_actors():
        try:
            folder = str(actor.get_folder_path())
        except Exception:
            folder = ""
        folders[folder] = folders.get(folder, 0) + 1
        if folder not in samples:
            p = actor.get_actor_location()
            samples[folder] = (actor.get_actor_label(), p.x, p.y, p.z)
    for folder, count in sorted(folders.items()):
        sample = samples[folder]
        unreal.log_warning(
            "ROOM_FOLDER MAP={} FOLDER='{}' COUNT={} SAMPLE='{}' POS=({:.1f},{:.1f},{:.1f})".format(
                map_path, folder, count, sample[0], sample[1], sample[2], sample[3]
            )
        )
