// a player's ping: the pal goes to what they look at, and does there what it's for. At nothing, or at the pal: it's up to its own mind again
//  - a button it pushes, a plate it stands on, a crate it picks up, and with one in its hands it puts that there. Anywhere else it goes and waits
#define ping_far 24.0f              // metres

#define ping_near 0.9f              // metres from a thing's middle it's still meant
#define ping_shows 2.5              // seconds its mark's there

typedef struct {
    entity e;
    float3 at;
    byte there;
} ping_place;

// what's looked at: where that is, and the closest thing by it
static ping_place ping_looks(ecs* world, entity character) {
    const entity camera = zox_get_link(world, character, CameraLink);
    ping_place ping = { 0 };
    if (!zox_valid(camera)) {
        return ping;
    }
    const float3 eye = zox_getv(camera, Position3D), way = float4_rotate_float3(zox_getv(camera, Rotation3D), (float3) { 0, 0, -1 });
    collider_boxes3 boxes = collider_boxes3_gather(world);
    float along;
    float3 normal;
    ping.there = collider_boxes3_ray(&boxes, eye, float3_add(eye, float3_scale(way, ping_far)), &along, &normal) >= 0;
    collider_boxes3_dispose(&boxes);
    ping.at = float3_add(eye, float3_scale(way, ping_far * along));
    float closest = ping_near;
    zox_each_begin(LevelRest);
        if (e == character || !(zox_has(e, LevelSwitch) || zox_has(e, Loose3D) || zox_has(e, Pal))) {
            continue;
        }
        // how far off the line of sight it is, no further than what stops that
        const float3 to = float3_sub(zox_getv(e, Position3D), eye);
        const float on = float3_dot(to, way);
        const float off = float3_length(float3_sub(to, float3_scale(way, on)));
        if (on > 0 && on < ping_far * along + 0.5f && off < closest) {
            closest = off;
            ping.e = e;
        }
    zox_each_end();
    return ping;
}

// gives back what it's going to do, in a word or two
static const char* pal_pinged(ecs* world, entity pal, const ping_place* ping) {
    friend_mind* f = friend_mind_of(world, pal);
    friend_forgets(f);
    if (!ping->there || (ping->e && zox_has(ping->e, Pal))) {
        return "as you like";
    }
    const float3 at = ping->e ? zox_getv(ping->e, Position3D) : ping->at;
    char words[64];
    const char* says = ping->e && zox_has(ping->e, LevelSwitch) ? "stand there" : "go there";
    const byte holds = body_held(world, pal) != 0;
    if (ping->e && zox_has(ping->e, LevelButton)) {
        says = "push it";
        snprintf(words, sizeof(words), "push %.2f %.2f %.2f", at.x, at.y, at.z);
    } else if (ping->e && zox_has(ping->e, Loose3D) && !holds) {
        says = "get it";
        snprintf(words, sizeof(words), "grab at %.2f %.2f %.2f", at.x, at.y, at.z);
    } else {
        says = holds ? "put it there" : says;
        snprintf(words, sizeof(words), holds ? "put %.2f %.2f %.2f" : "go %.2f %.2f %.2f", at.x, at.y, at.z);
    }
    friend_told(f, words);
    friend_told(f, "stay");
    return says;
}

// a mark where it's sent, over a thing that's there
static void spawn_ping_mark(ecs* world, entity level, const ping_place* ping) {
    float3 at = ping->at;
    if (ping->e) {
        at = zox_getv(ping->e, Position3D);
        at.y += zox_getv(ping->e, Bounds3D).y;
    }
    const entity e = spawn_build(world, level, "ping_mark", at, quaternion_identity);
    zox_setv(e, DestroyInTime, ping_shows);
}

static void zoles_ping_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        const entity character = player3_acts_with(world, get_input_action_player(world, it->entities[i]));
        if (!character) {
            continue;
        }
        const ping_place ping = ping_looks(world, character);
        const char* says = NULL;
        zox_each_begin(Pal);
            says = pal_pinged(world, e, &ping);
        zox_each_end();
        if (!says) {
            continue;
        }
        const entity player = get_input_action_player(world, it->entities[i]);
        spawn_toast(world, zox_get_link(world, player, CanvasLink), says);
        if (ping.there && !(ping.e && zox_has(ping.e, Pal))) {
            zox_each_begin(Level);
                spawn_ping_mark(world, e, &ping);
            zox_each_end();
        }
    }
}
