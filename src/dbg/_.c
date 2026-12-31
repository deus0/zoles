// --says <file>: a dev tool, what's going on written there ten times a second, for play from a script (doc/howto/remote_playtest.md in the engine)
//  - everyone's place, the way they face and what they do, the crates, the plates, the doors and lifts, the portals
typedef struct {
    char path[256];
    double last;
} zoles_says;
zoxc(ZolesSays, zoles_says);

static void zoles_says_write(ecs* world, const char* path) {
    FILE* file = fopen(path, "w");
    if (!file) {
        return;
    }
    fprintf(file, "time %.1f\n", zox_current_time);
    zox_each_begin(CapsuleBody);
        const float3 at = zox_getv(e, Position3D), face = float4_rotate_float3(zox_getv(e, Rotation3D), float3_forward);
        fprintf(file, "%s at %.2f %.2f %.2f faces %.0f ground %i", zox_has(e, Pal) ? "pal" : zox_get_link(world, zox_players[0], CharacterLink) == e ? "p1" : "p2",
            at.x, at.y - zox_getv(e, Bounds3D).y, at.z, atan2f(face.x, face.z) * radians_to_degrees, zox_getv(e, Grounded));
        const entity skeleton = get_skeleton(world, e);
        if (zox_valid(skeleton) && zox_has(skeleton, Handling)) {
            const body_handling h = zox_get(skeleton, Handling)->value;
            fprintf(file, " hands %i for %.1f lifts %i", h.kind, h.time, h.lifts);
        }
        const entity camera = zox_get_link(world, e, CameraLink);
        if (zox_valid(camera)) {
            const float3 look = float4_rotate_float3(zox_getv(camera, Rotation3D), (float3) { 0, 0, -1 });
            fprintf(file, " looks %.0f %.0f", atan2f(look.x, look.z) * radians_to_degrees, asinf(look.y) * radians_to_degrees);
        }
        if (zox_has(e, Pal)) {
            const float3 way = zox_getv(e, PalWay);
            fprintf(file, " to %.2f %.2f %.2f near %.2f", way.x, way.y, way.z, zox_getv(e, PalNear));
        }
        fprintf(file, "\n");
    zox_each_end();
    zox_each_begin(Loose3D);
        const float3 at = zox_getv(e, Position3D);
        fprintf(file, "crate at %.2f %.2f %.2f ground %i\n", at.x, at.y, at.z, zox_getv(e, Grounded));
    zox_each_end();
    zox_each_begin(LevelSwitch);
        fprintf(file, "plate chamber %i %s %s\n", zox_getv(e, LevelSection), zox_has(e, SwitchAll) ? "all" : zox_has(e, SwitchCrate) ? "crate" : "any", zox_has(e, SwitchOn) ? "on" : "off");
    zox_each_end();
    zox_each_begin(LevelRise);
        fprintf(file, "%s chamber %i power %i up %.2f\n", zox_has(e, LevelLift) ? "lift" : "door", zox_getv(e, LevelSection), zox_has(e, LevelPowered),
            zox_getv(e, Position3D).y - zox_getv(e, LevelRest).y);
    zox_each_end();
    zox_each_begin(Portal);
        const float3 at = zox_getv(e, Position3D), out = float4_rotate_float3(zox_getv(e, Rotation3D), (float3) { 0, 0, 1 });
        fprintf(file, "portal %i at %.2f %.2f %.2f out %.0f %.0f %.0f linked %i\n", zox_has(e, PortalSlot) ? zox_getv(e, PortalSlot) : 9, at.x, at.y, at.z, out.x, out.y, out.z,
            zox_valid(zox_get_link(world, e, PortalLink)));
    zox_each_end();
    fclose(file);
}

void zoles_says_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_out(ZolesSays);
    for (int i = 0; i < it->count; i++) {
        zox_sys_o(ZolesSays, says);
        if (zox_current_time - says->value.last >= 0.1) {
            says->value.last = zox_current_time;
            zoles_says_write(world, says->value.path);
        }
    }
    zox_sys_on_end();
} zoxd_system(zoles_says_system);

static void zoles_says_to(ecs* world, const char* path) {
    const entity e = zox_new();
    zoles_says says = { .last = 0 };
    snprintf(says.path, sizeof(says.path), "%s", path);
    zox_setv(e, ZolesSays, says);
}

static void zox_debug_zoles(ecs* world) {
    zoxd(ZolesSays);
    zox_system_1(
        zoles_says_system,
        zoxp_dbg_end,
        [out] zoxgame.ZolesSays
    );
}
