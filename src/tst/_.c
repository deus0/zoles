// tst: zoles_boot, zoles starts and runs a second with no errors
//  - run: make test
static double zox_tst_zoles_boot_time = 0;

byte zox_tst_zoles_boot_ready(ecs* world) {
    (void) world;
    zox_tst_waiting = "a second to go by";
    if (!zox_tst_zoles_boot_time) {
        zox_tst_zoles_boot_time = zox_current_time;
    }
    return zox_current_time - zox_tst_zoles_boot_time > 1;
}

void zox_tst_zoles_boot_check(ecs* world) {
    (void) world;
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(errors == 0, "[%u] errors logged", errors);
}

// tst: zoles_level, all the chambers built with no errors, and no two builds' faces on each other, which flicker: as designed, then as two realms have them
//  - run: bash bsh/tst.sh zoles_level --game zoles
static entity zox_tst_zoles_level;
static const char* const zox_tst_zoles_levels[] = { "%s", "%s seed=7", "%s seed=42" };
static byte zox_tst_zoles_level_at;

static void zox_tst_zoles_level_flickers(ecs* world) {
    const int flickers = builder_overlaps_there(world, zoles_level, 0.01f);
    zox_tst_check(!flickers, "[%i] faces of level [%i] are on others", flickers, zox_tst_zoles_level_at);
}

byte zox_tst_zoles_level_ready(ecs* world) {
    if (!zox_tst_zoles_level) {
        char name[64];
        snprintf(name, sizeof(name), zox_tst_zoles_levels[zox_tst_zoles_level_at], zoles_level);
        zox_tst_zoles_level = spawn_level(world, 0, name, 1);
    }
    zox_tst_waiting = "the level";
    if (!zox_has(zox_tst_zoles_level, LevelBuilt)) {
        return 0;
    }
    zox_tst_zoles_level_flickers(world);
    zox_delete(zox_tst_zoles_level);
    zox_tst_zoles_level = 0;
    return ++zox_tst_zoles_level_at == sizeof(zox_tst_zoles_levels) / sizeof(*zox_tst_zoles_levels);
}

void zox_tst_zoles_level_check(ecs* world) {
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(errors == 0, "[%u] errors logged", errors);
    (void) world;
}

// tst: play_<puzzle>, each puzzle can be solved: two robots go through it by its moves (res/plays), by their real walks, jumps, hands and shots
//  - run: bash bsh/tst.sh play_office_1 --game zoles
static const char* const zox_tst_plays[] = {
    "office_1", "office_2", "office_3", "office_4", "office_5", "office_6", "office_7",
    "lab_1", "lab_2", "lab_3", "lab_4", "lab_5", "lab_6", "lab_7",
    "cake_1", "cake_2", "cake_3", "cake_4", "cake_5", "cake_6", "cake_7",
};

static byte zox_tst_play_state(ecs* world) {
    byte state = play_waits;
    zox_each_begin(PlayState);
        state = zox_getv(e, PlayState);
    zox_each_end();
    return state;
}

static byte zox_tst_play_ready(ecs* world) {
    zox_tst_step(1.0 / 60);
    zox_tst_waiting = "the puzzle to be solved";
    return zox_tst_play_state(world) >= play_solves;
}

static void zox_tst_play_check(ecs* world) {
    zox_tst_check(zox_tst_play_state(world) == play_solves, "[%s] wasn't solved by its play", zoles_level);
}

static void zox_tsts_plays(void) {
    static char names[sizeof(zox_tst_plays) / sizeof(*zox_tst_plays)][32], args[sizeof(zox_tst_plays) / sizeof(*zox_tst_plays)][64];
    for (size_t i = 0; i < sizeof(zox_tst_plays) / sizeof(*zox_tst_plays); i++) {
        snprintf(names[i], sizeof(names[i]), "play_%s", zox_tst_plays[i]);
        snprintf(args[i], sizeof(args[i]), "--level %s --plays", zox_tst_plays[i]);
        zox_tst_add(names[i], zox_tst_play_ready, zox_tst_play_check, 180);
        zox_tst_set_args(names[i], args[i]);
    }
}

// tst: pal_lets_out, the player's in the mail room's store with the parcel on its floor: the pal stays on the plate that holds its door, and made to leave it goes back
//  - run: bash bsh/tst.sh pal_lets_out --game zoles
static byte zox_tst_pal_step;
static double zox_tst_pal_since;

static byte zox_tst_pal_held(ecs* world) {
    byte held = 0;
    zox_each_begin(LevelSwitch);
        held |= pal_plate_held(world, e) && zox_has(e, SwitchOn);
    zox_each_end();
    return held;
}

static byte zox_tst_pal_lets_out_ready(ecs* world) {
    zox_tst_step(1.0 / 60);
    const entity character = zox_get_link(world, zox_players[0], CharacterLink);
    entity pal = 0;
    zox_each_begin(Pal);
        pal = e;
    zox_each_end();
    zox_tst_waiting = "the pal to hold the store's plate";
    if (!zox_valid(character) || !pal) {
        return 0;
    }
    if (zox_tst_pal_step % 2 == 0) {
        if (!zox_tst_pal_held(world)) {
            return 0;
        }
        robot_put(world, character, (float3) { -2.8f, 0, 1 });       // in the store
        zox_tst_pal_since = zox_current_time;
        zox_tst_pal_step++;
    } else if (zox_current_time - zox_tst_pal_since > 8) {
        zox_tst_check(zox_tst_pal_held(world), "it left the plate, the player's shut in");
        if (zox_tst_pal_step == 3) {
            return 1;
        }
        robot_put(world, pal, (float3) { 2, 0, -1 });
        zox_tst_step(1.0 / 60);
        zox_tst_pal_step++;
    }
    return 0;
}

static void zox_tst_pal_lets_out_check(ecs* world) {
    zox_tst_check(zox_tst_pal_held(world), "the plate isn't held");
}

void zox_tsts_zoles() {
    zox_tsts_plays();
    zox_tst_add("pal_lets_out", zox_tst_pal_lets_out_ready, zox_tst_pal_lets_out_check, 60);
    zox_tst_set_args("pal_lets_out", "--level office_3");
    zox_tst_add("zoles_level", zox_tst_zoles_level_ready, zox_tst_zoles_level_check, 120);
    zox_tst_add("zoles_boot", zox_tst_zoles_boot_ready, zox_tst_zoles_boot_check, 60);
}
