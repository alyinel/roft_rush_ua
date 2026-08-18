import unreal

MAPS = [
    "/Game/Levels/DefaultLevel",
    "/Game/Isometric-Interiors/Maps/Map_1",
    "/Game/Isometric-Interiors/Maps/Map_2",
    "/Game/Isometric-Interiors/Maps/Map_3",
    "/Game/Isometric-Interiors/Maps/Map_4",
    "/Game/Isometric-Interiors/Maps/Map_5",
]

level_subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
actor_subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

for map_path in MAPS:
    if not level_subsystem.load_level(map_path):
        unreal.log_error("ROOM_SCAN LOAD_FAILED " + map_path)
        continue

    actors = actor_subsystem.get_all_level_actors()
    minimum = unreal.Vector(1.0e20, 1.0e20, 1.0e20)
    maximum = unreal.Vector(-1.0e20, -1.0e20, -1.0e20)
    bounded = 0
    classes = {}

    for actor in actors:
        class_name = actor.get_class().get_name()
        classes[class_name] = classes.get(class_name, 0) + 1
        try:
            origin, extent = actor.get_actor_bounds(False, False)
        except Exception:
            continue
        if extent.x <= 0.01 and extent.y <= 0.01 and extent.z <= 0.01:
            continue
        if max(extent.x, extent.y, extent.z) > 100000.0:
            continue
        minimum.x = min(minimum.x, origin.x - extent.x)
        minimum.y = min(minimum.y, origin.y - extent.y)
        minimum.z = min(minimum.z, origin.z - extent.z)
        maximum.x = max(maximum.x, origin.x + extent.x)
        maximum.y = max(maximum.y, origin.y + extent.y)
        maximum.z = max(maximum.z, origin.z + extent.z)
        bounded += 1

    class_summary = ",".join(f"{name}:{count}" for name, count in sorted(classes.items()))
    unreal.log_warning(
        "ROOM_SCAN MAP={} ACTORS={} BOUNDED={} MIN=({:.1f},{:.1f},{:.1f}) MAX=({:.1f},{:.1f},{:.1f}) CLASSES={}".format(
            map_path, len(actors), bounded,
            minimum.x, minimum.y, minimum.z,
            maximum.x, maximum.y, maximum.z,
            class_summary,
        )
    )

unreal.SystemLibrary.request_exit(False)
