// a robot of its model (res/graphs/poly/robot), its bones where that has them
// one's own colour, each: one of its realm's two lights, or these with no theme
static const struct { const char* role; color band; } robot_shells[] = { { "signal", { 235, 130, 70, 255 } }, { "counter", { 70, 150, 200, 255 } } };

static color_rgb robot_band(ecs* world, entity realm, byte which) {
    return color_to_color_rgb(color_of_role(world, realm, find_color_role(world, robot_shells[which % 2].role), robot_shells[which % 2].band, 0));
}

// its gun in its hand once that's there (sys/gun.c), and a skill for each of its two portals
static void robot_gets_guns(ecs* world, entity e, entity skeleton, color_rgb band) {
    zox_setv(skeleton, GunBand, band);
    for (byte slot = 0; slot < 2; slot++) {
        const entity gun = spawn_user_skill(world, e, prefab_skill_portal);
        zox_add(gun, PortalGun);
        zox_setv(gun, PortalSlot, slot);
    }
}

// a robot, with its guns where its realm's have been found. player: 0 a pal. A player's own head is hidden from its own eyes alone
static entity spawn_robot(ecs* world, entity player, entity realm, float3 place, byte which) {
    const float3 at = { place.x, place.y + robot_height * 0.5f + 0.02f, place.z };
    const entity e = spawn_walker(world, player, realm, 0, at, robot_radius, robot_height);
    const color_rgb band = robot_band(world, realm, which);
    char model[64];
    snprintf(model, sizeof(model), "robot tall=%g smooth=0 band=%i,%i,%i seed=%i", robot_height, band.r, band.g, band.b, zoles_seed(world, realm, "robot", which));     // it turns: lit as it's drawn
    const entity skeleton = spawn_model_body(world, e, model, robot_height, robot_mass, player ? zox_get_link(world, player, CameraLink) : 0);
    zox_add(skeleton, HoldsAhead);
    zox_setv(e, Robot, which % 2);
    zox_setv(skeleton, Seed, zoles_seed(world, realm, "gun", which));
    zox_setv(e, LevelRest, at);
    if (zox_has(zox_get_link(world, realm, ProgressLink), GunsFound)) {
        robot_gets_guns(world, e, skeleton, band);
    }
    return e;
}
