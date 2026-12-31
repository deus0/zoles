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

// tst: zoles_level, all the chambers built with no errors, and no two builds' faces on each other, which flicker
//  - run: bash bsh/tst.sh zoles_level --game zoles
static entity zox_tst_zoles_level;

byte zox_tst_zoles_level_ready(ecs* world) {
    if (!zox_tst_zoles_level) {
        zox_tst_zoles_level = spawn_level(world, 0, zoles_level, 1);
    }
    zox_tst_waiting = "the level";
    return zox_has(zox_tst_zoles_level, LevelBuilt);
}

void zox_tst_zoles_level_check(ecs* world) {
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(errors == 0, "[%u] errors logged", errors);
    const int flickers = builder_overlaps_there(world, zoles_level, 0.01f);
    zox_tst_check(!flickers, "[%i] faces of it are on others", flickers);
    zox_delete(zox_tst_zoles_level);
}

void zox_tsts_zoles() {
    zox_tst_add("zoles_level", zox_tst_zoles_level_ready, zox_tst_zoles_level_check, 120);
    zox_tst_add("zoles_boot", zox_tst_zoles_boot_ready, zox_tst_zoles_boot_check, 60);
}
