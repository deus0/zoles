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

void zox_tsts_zoles() {
    zox_tst_add("zoles_level", zox_tst_zoles_level_ready, zox_tst_zoles_level_check, 120);
    zox_tst_add("zoles_boot", zox_tst_zoles_boot_ready, zox_tst_zoles_boot_check, 60);
}
