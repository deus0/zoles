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

void zox_tsts_zoles() {
    zox_tst_add("zoles_boot", zox_tst_zoles_boot_ready, zox_tst_zoles_boot_check, 60);
}
