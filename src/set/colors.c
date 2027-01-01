// What colours are for in zoles, in place of the engine's own roles of those names (colors/ins/role.c). A realm has its colours, and they're held in here: what's walked
//  on is still concrete
static void zoles_color_roles(ecs* world) {
    // shells stay pale, a little of their realm's
    zox_add(spawn_color_role(world, "primary", 0.55f, 0.6f), ColorFirst);
    // concrete: a tint
    spawn_color_role_at(world, "stone", 0.3f, 0, zox_id(ColorNeutral), zox_id(ColorLight), zox_id(ColorVivid));
    // a robot's two portals: the realm's two lights, as its gates have
    spawn_color_light(world, "portal_a", 0);
    spawn_color_light(world, "portal_b", 180);
}

// a seed of a few letters, for a build's name: of a realm's, by what it's for
static int zoles_seed(ecs* world, entity realm, const char* what, uint which) {
    return 1 + (uint) seed_of(zox_getv(realm, Seed), what, which) % 998;
}
