// the scene behind the menu, one of it
static void zoles_menu_shown(ecs* world) {
    entity_array_d* scenes = zox_each_collect(world, zox_id(MenuScene));
    if (!scenes->size) {
        spawn_menu_scene(world);
    }
    dispose_entity_array_d(scenes);
}

// it boots to its menu, or into a new realm where it's told what to play, or tested
static void zoles_boot_event(iter* it) {
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(GameState);
#ifdef zox_tests
    zoles_plays |= zox_tst_selected != NULL;
#endif
    if (zoles_plays) {
        game_play_at_boot_event(it);
        return;
    }
    for (int i = 0; i < it->count; i++) {
        zox_sys_i(GameState, state);
        if (state->value == zox_game_boot) {
            zoles_menu_shown(world);
        }
    }
    game_menu_at_boot_event(it);
}

// back from a game
static void zoles_menu_event(iter* it) {
    zox_sys_world();
    zoles_menu_shown(world);
}
