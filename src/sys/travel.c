// From one level to another: a switch tells where ("go hub"), the old level goes, and the robots ride a lift's cabin, far over it all, till the new one's built
//  - what else a switch can tell, more of them with a ; between: "guns" they've found theirs, "done 1" a chamber's done
static const float3 travel_cabin_at = { 0, 400, 0 };
static const float3 travel_places[2] = { { -0.5f, 0, 0.3f }, { 0.5f, 0, 0.3f } };

static const char* zoles_level_needs_guns_not[] = { "hub", "office" };

// do robots who start in a level have their guns: the first chamber's and the hub before it haven't
static byte zoles_level_has_guns(const char* level) {
    byte has = 1;
    for (size_t i = 0; i < sizeof(zoles_level_needs_guns_not) / sizeof(*zoles_level_needs_guns_not); i++) {
        has &= strncmp(level, zoles_level_needs_guns_not[i], strlen(zoles_level_needs_guns_not[i])) != 0;
    }
    return has;
}

static void zoles_level_spawn(ecs* world, entity realm, const char* name) {
    char level[64];
    snprintf(level, sizeof(level), "%s seed=%i", name, zoles_seed(world, realm, "level", 0));
    spawn_level(world, realm, level, zoles_alone && players_playing < 2);
}

static void robot_put(ecs* world, entity e, float3 place) {
    const float3 at = { place.x, place.y + robot_height * 0.5f + 0.02f, place.z };
    zox_setv(e, Position3D, at);
    zox_setv(e, Velocity3D, float3_zero);
    zox_setv(e, LevelRest, at);
    if (zox_has(e, Pal)) {
        zox_setv(e, PalWay, place);
        friend_forgets(friend_mind_of(world, e));
    }
}

static void robots_let_go(ecs* world) {
    zox_each_begin(Robot);
        body_let_go(world, e);
        for (byte slot = 0; slot < 2; slot++) {
            const entity portal = portal_cast_of(world, e, slot);
            if (portal) {
                portal_close(world, portal);
            }
        }
    zox_each_end();
}

static void robots_put(ecs* world, const float3* places) {
    zox_each_begin(Robot);
        robot_put(world, e, places[zox_getv(e, Robot) % 2]);
    zox_each_end();
}

void zoles_travel_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_out(TravelsTo);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_o(TravelsTo, to);
        float3 places[2];
        if (!to->value.waits) {
            robots_let_go(world);
            for (int j = 0; j < 2; j++) {
                places[j] = float3_add(travel_cabin_at, travel_places[j]);
            }
            robots_put(world, places);
            zox_each_begin(Level);
                zox_delete(e);
            zox_each_end();
            to->value.waits = 1;
        } else if (to->value.waits == 1) {
            zoles_level_spawn(world, e, to->value.value);       // the frame after: the old one's spawns are gone
            to->value.waits = 2;
        } else if (zoles_starts(world, places)) {
            robots_put(world, places);
            zoles_tells_done(world, e);
            zox_remove(e, TravelsTo);
        }
    }
    zox_sys_on_end();
} zoxd_system(zoles_travel_system);
