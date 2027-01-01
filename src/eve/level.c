// a realm is being made: its colours, its sun and sky, and its level, all by its seed
static void zoles_realm_event(iter* it) {
    zox_sys_world();
    const SkyPalette day = { { 150, 170, 190 }, { 200, 205, 210 } };
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        spawn_day_sky(world, e, (color_rgb) { 230, 230, 230 }, day);
        spawn_color_theme(world, e, zox_getv(e, Seed));
        spawn_progress(world, e, zoles_level_has_guns(zoles_level));
        zoles_level_spawn(world, e, zoles_level);
        spawn_build(world, e, "cabin", travel_cabin_at, quaternion_identity);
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
        zox_sys_e();
        zox_sys_i(LevelSection, section);
        if (zox_has(e, LevelTells)) {
            continue;           // a way out (zoles_told_event)
        }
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

// its robots have found their portal guns
static void zoles_guns_found(ecs* world, entity realm) {
    const entity progress = zoles_progress(world, realm);
    if (!zox_valid(progress) || zox_has(progress, GunsFound)) {
        return;
    }
    zox_add(progress, GunsFound);
    zox_each_begin(Robot);
        robot_gets_guns(world, e, get_skeleton(world, e), robot_band(world, realm, zox_getv(e, Robot)));
    zox_each_end();
    for (byte j = 0; j < players_playing; j++) {
        spawn_toast(world, zox_get_link(world, zox_players[j], CanvasLink), "portal guns!");
    }
}

// a switch went on that has words for the game: "go <level>", "guns", "done <chamber>", a ; between
static void zoles_told_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        const entity e = it->entities[i];
        const entity realm = zox_get_parent(world, zox_get_parent(world, e));
        if (zox_has(e, SwitchTold) || !zox_valid(realm)) {
            continue;
        }
        char words[64];
        snprintf(words, sizeof(words), "%s", zox_get(e, TextValue)->value);
        for (const char* word = words; word[0]; word += word[0] == ';') {
            travels_to to = { 0 };
            int done = 0;
            if (!strncmp(word, "guns", 4)) {
                zoles_guns_found(world, realm);
            } else if (sscanf(word, "done %i", &done) == 1) {
                const entity progress = zoles_progress(world, realm);
                if (zox_valid(progress)) {
                    zox_setm(progress, ChambersDone, zox_getv(progress, ChambersDone) | 1 << (done - 1));
                }
            } else if (sscanf(word, "go %31[^;]", to.value) == 1 && !zox_has(realm, TravelsTo)) {
                zox_setv(realm, TravelsTo, to);
            }
            word += strcspn(word, ";");
        }
    }
}
