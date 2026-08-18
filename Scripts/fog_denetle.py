import unreal

world = unreal.EditorLevelLibrary.get_editor_world()
actors = unreal.GameplayStatics.get_all_actors_of_class(world, unreal.Actor)
unreal.log_warning("FOG_DENETIM_BASLANGIC actor_count={}".format(len(actors)))
for actor in actors:
    components = actor.get_components_by_class(unreal.ExponentialHeightFogComponent)
    for component in components:
        unreal.log_warning(
            "FOG_DENETIM owner={} class={} visible={} density={} start={} cutoff={} opacity={} volumetric={}".format(
                actor.get_actor_label(),
                actor.get_class().get_name(),
                component.is_visible(),
                component.get_editor_property("fog_density"),
                component.get_editor_property("start_distance"),
                component.get_editor_property("fog_cutoff_distance"),
                component.get_editor_property("fog_max_opacity"),
                component.get_editor_property("enable_volumetric_fog"),
            )
        )
