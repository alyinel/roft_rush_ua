import unreal

level_subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
actor_subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

for index in range(1, 6):
    name = "Ev_{}_Buyuk".format(index) if index == 5 else "Ev_{}".format(index)
    path = "/Game/Levels/ImportedInteriors/" + name
    level_subsystem.load_level(path)
    for actor in actor_subsystem.get_all_level_actors():
        label = actor.get_actor_label()
        if "Floor" in label or "floor" in label:
            p = actor.get_actor_location()
            try:
                origin, extent = actor.get_actor_bounds(False, False)
            except Exception:
                extent = unreal.Vector()
            unreal.log_warning("ROOM_ANCHOR MAP={} LABEL={} POS=({:.1f},{:.1f},{:.1f}) EXT=({:.1f},{:.1f},{:.1f})".format(
                path, label, p.x, p.y, p.z, extent.x, extent.y, extent.z
            ))
