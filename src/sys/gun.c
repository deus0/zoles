// a robot's gun into its right hand, once its bones are there: it points ahead (HoldsAhead), a band on it its robot's colour
//  - carrying a crate its hand's the crate's, the gun with it
void robot_gun_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(GunBand);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(GunBand, band);
        const entity hand = zox_get_link(world, e, HandBoneLink);
        if (!zox_valid(hand)) {
            continue;
        }
        spawn_robot_gun(world, hand, band->value, zox_getv(e, Seed));
        zox_remove(e, GunBand);
    }
    zox_sys_on_end();
} zoxd_system(robot_gun_system);
