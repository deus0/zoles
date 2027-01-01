// a realm is being made: its colours, its sun and sky, and its level, all by its seed
static void zoles_realm_event(iter* it) {
    zox_sys_world();
    const SkyPalette day = { { 150, 170, 190 }, { 200, 205, 210 } };
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        spawn_day_sky(world, e, (color_rgb) { 230, 230, 230 }, day);
        spawn_color_theme(world, e, zox_getv(e, Seed));
        char level[64];
        snprintf(level, sizeof(level), "%s seed=%i", zoles_level, zoles_seed(world, e, "level", 0));
        spawn_level(world, e, level, zoles_alone && players_playing < 2);
    }
}

// the player's state changed: the ui it plays with, and nothing behind a menu that's gone
static void zoles_player_event(iter* it) {
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(PlayerState);
    for (int i = 0; i < it->count; i++) {
        zox_sys_i(PlayerState, state);
        if (state->value == zox_player_state_playing) {
            entity_array_d* scenes = zox_each_collect(world, zox_id(MenuScene));
            for (size_t j = 0; j < scenes->size; j++) {
                zox_delete(scenes->data[j]);
            }
            dispose_entity_array_d(scenes);
        }
    }
    player_state_each(it, player_state_crosshair);
    player_state_each(it, player_state_touch_ui);
}

// all of them on a chamber's last plate: it's done, and whoever falls from here on starts at the next one
static void zoles_goal_event(iter* it) {
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(LevelSection);
    for (int i = 0; i < it->count; i++) {
        zox_sys_i(LevelSection, section);
        int next = 256;         // the section after it, 256: none
        float3 at = float3_zero;
        zox_each_begin(LevelSpawn);
            const byte its = zox_getv(e, LevelSection);
            if (its > section->value && its < next) {
                next = its;
                at = zox_getv(e, Position3D);
            }
        zox_each_end();
        const char* said = next < 256 ? "done" : "all done";    // short: it's on half a screen, played by two
        for (byte j = 0; j < players_playing; j++) {
            spawn_toast(world, zox_get_link(world, zox_players[j], CanvasLink), said);
        }
        zox_log("[zoles] %s", said);
        if (next == 256) {
            continue;
        }
        zox_each_begin(CapsuleBody);
            if (zox_has(e, LevelRest)) {
                zox_setv(e, LevelRest, float3_add(at, ((float3) { 0, robot_height * 0.5f, 0 })));
            }
        zox_each_end();
    }
}
