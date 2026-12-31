// a robot of its model (res/graphs/poly/robot), its bones where that has them
// one's own colour, and how many eyes, each
static const color_rgb robot_shells[] = { { 235, 130, 70 }, { 70, 150, 200 } };

// a robot with its two portal guns. player: 0 a pal. A player's own head is hidden from its own eyes alone
static entity spawn_robot(ecs* world, entity player, entity realm, float3 place, byte which) {
    const float3 at = { place.x, place.y + robot_height * 0.5f + 0.02f, place.z };
    const entity e = spawn_walker(world, player, realm, 0, at, robot_radius, robot_height);
    const color_rgb band = robot_shells[which % 2];
    char model[64];
    snprintf(model, sizeof(model), "robot tall=%g smooth=0 band=%i,%i,%i eyes=%i", robot_height, band.r, band.g, band.b, which % 2 ? 1 : 2);     // it turns: lit as it's drawn
    const entity skeleton = spawn_model_body(world, e, model, robot_height, robot_mass, player ? zox_get_link(world, player, CameraLink) : 0);
    zox_add(skeleton, HoldsAhead);
    zox_setv(skeleton, GunBand, band);
    zox_setv(e, LevelRest, at);
    for (byte slot = 0; slot < 2; slot++) {
        const entity gun = spawn_user_skill(world, e, prefab_skill_portal);
        zox_add(gun, PortalGun);
        zox_setv(gun, PortalSlot, slot);
    }
    return e;
}
