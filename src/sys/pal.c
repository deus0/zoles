/*
The pal: a robot nobody plays that helps the one somebody does

It makes up its mind a few times a second, by the chamber they're in (the first whose last plate isn't on):
 1. a plate that needs a crate has none: it fetches one it can get to and puts it there
 2. it can get to the last plate: it waits on it
 3. a plate anyone can press, not held by someone else: it stands on it
 4. else it follows the player
It gets about by the level's own ways, and through whatever portals are open: with nobody to tell it to (friend.c) it opens none itself.
*/
#define pal_thinks 0.25f            // seconds between
#define pal_follows 1.6f            // metres from its player it stops at
#define pal_grabs 0.62f             // metres from a crate's middle it takes hold of it
#define pal_grab_tries 10           // thoughts it gives its hands to get hold of a crate, then it goes round it a bit
#define pal_round_tries 4
#define pal_stall_time 1.2f         // seconds before it jumps

// a pal making up its mind
typedef struct {
    ecs* world;
    entity e;
    float3 feet;
    float3 way;
    float close;
} pal_mind;

static float pal_across(float3 a, float3 b) {
    return hypotf(a.x - b.x, a.z - b.z);
}

// walks to a place, if there's a way: in at a portal once it's in front of it
static byte pal_goes(pal_mind* m, float3 to, float close) {
    const level_path path = level_path_find(m->world, m->feet, to);
    if (!path.found) {
        return 0;
    }
    const byte in = path.portal && pal_across(m->feet, path.next) < 0.3f;
    m->way = in ? path.into : path.next;
    m->close = in || path.portal || pal_across(path.next, to) > 0.05f ? 0.1f : close;
    return 1;
}

// the chamber they're in: its last plate, 0 once all are done
static entity pal_goal(ecs* world) {
    entity goal = 0;
    zox_each_begin(SwitchAll);
        if (!zox_has(e, SwitchOn) && zox_has(e, LevelSwitch) && (!goal || zox_getv(e, LevelSection) < zox_getv(goal, LevelSection))) {
            goal = e;
        }
    zox_each_end();
    return goal;
}

// a plate of a chamber that isn't on, for a crate or for anyone; one it's on itself still counts
static entity pal_switch(const pal_mind* m, byte section, byte crate) {
    ecs* world = m->world;
    entity found = 0;
    zox_each_begin(LevelSwitch);
        if (zox_has(e, SwitchAll) || zox_getv(e, LevelSection) != section || !zox_has(e, SwitchCrate) != !crate) {
            continue;
        }
        const float3 half = zox_getv(e, Bounds3D);
        const float3 at = zox_getv(e, LevelRest);
        const byte mine = fabsf(at.x - m->feet.x) < half.x && fabsf(at.z - m->feet.z) < half.z && fabsf(at.y - m->feet.y) < 0.5f;
        if (!zox_has(e, SwitchOn) || (mine && !crate)) {
            found = e;
        }
    zox_each_end();
    return found;
}

static byte pal_crate_held_by_another(ecs* world, entity pal, entity crate) {
    byte held = 0;
    zox_each_begin(CapsuleBody);
        held |= e != pal && zox_has(e, Character3) && body_holds(world, e, crate);
    zox_each_end();
    return held;
}

static float3 pal_crate_feet(ecs* world, entity crate) {
    const float3 at = zox_getv(crate, Position3D);
    return (float3) { at.x, at.y - zox_getv(crate, Bounds3D).y, at.z };
}

// is a crate on a plate that wants one already
static byte pal_crate_placed(ecs* world, entity crate) {
    const float3 at = pal_crate_feet(world, crate);
    byte placed = 0;
    zox_each_begin(SwitchCrate);
        if (zox_has(e, SwitchOn)) {
            const float3 half = zox_getv(e, Bounds3D), plate = zox_getv(e, LevelRest);
            placed |= fabsf(at.x - plate.x) < half.x && fabsf(at.z - plate.z) < half.z && fabsf(at.y - plate.y) < 0.5f;
        }
    zox_each_end();
    return placed;
}

// its hands didn't get hold of it from here: off to its side, to try from there
static void pal_goes_round(pal_mind* m, float3 at) {
    body_let_go(m->world, m->e);
    const float3 off = { m->feet.x - at.x, 0, m->feet.z - at.z };
    const float3 round = float3_scale(float4_rotate_float3(quaternion_from_axis_angle(float3_up, 0.9f), float3_normalize(off)), pal_grabs * 1.5f);
    m->way = float3_add(at, round);
    m->close = 0.1f;
}

// a crate for a plate: fetched, carried over it and let go of. 0 with none it can get to
static byte pal_carries(pal_mind* m, entity plate) {
    ecs* world = m->world;
    const float3 to = zox_getv(plate, LevelRest);
    entity crate = zox_get_link(world, m->e, PalCrate);
    if (zox_valid(crate) && body_holds(world, m->e, crate)) {
        zox_setv(m->e, PalTries, 0);
        if (pal_across(zox_getv(crate, Position3D), to) < 0.25f) {
            body_let_go(world, m->e);
            m->way = m->feet;
            return 1;
        }
        return pal_goes(m, to, 0.05f);
    }
    // the closest of the chamber's it can walk to, that's no use where it is
    crate = 0;
    float closest = FLT_MAX;
    zox_each_begin(Loose3D);
        if (!zox_has(e, LevelSection) || zox_getv(e, LevelSection) != zox_getv(plate, LevelSection) || pal_crate_held_by_another(world, m->e, e) ||
            pal_crate_placed(world, e)) {
            continue;
        }
        const level_path path = level_path_find(world, m->feet, pal_crate_feet(world, e));
        const float length = path.found ? path.length : pal_across(m->feet, zox_getv(e, Position3D)) < pal_grabs ? 0 : FLT_MAX;
        if (length < closest) {
            closest = length;
            crate = e;
        }
    zox_each_end();
    if (!crate) {
        return 0;
    }
    zox_set_link(world, m->e, PalCrate, crate);
    const float3 at = pal_crate_feet(world, crate);
    if (pal_across(m->feet, at) < pal_grabs && fabsf(m->feet.y - at.y) < 0.6f) {
        const byte tries = zox_getv(m->e, PalTries) + 1;
        zox_setv(m->e, PalTries, tries);
        m->way = at;
        m->close = 10;      // it stands there, turned to it
        if (tries <= pal_grab_tries) {
            body_hold(world, m->e, crate);
        } else {
            pal_goes_round(m, at);
        }
        return 1;
    }
    const byte tries = zox_getv(m->e, PalTries);
    if (tries > pal_grab_tries && tries < pal_grab_tries + pal_round_tries) {
        zox_setv(m->e, PalTries, tries + 1);
        pal_goes_round(m, at);
        return 1;
    }
    zox_setv(m->e, PalTries, 0);
    return pal_goes(m, at, pal_grabs - 0.05f);
}

#include "friend.c"

static void pal_decides(pal_mind* m) {
    ecs* world = m->world;
    if (friend_decides(m)) {
        return;
    }
    const entity goal = pal_goal(world);
    if (goal) {
        const byte section = zox_getv(goal, LevelSection);
        const entity weight = pal_switch(m, section, 1);
        if (weight && pal_carries(m, weight)) {
            return;
        }
        if (!weight && zox_valid(zox_get_link(world, m->e, PalCrate))) {
            body_let_go(world, m->e);
            zox_set_link(world, m->e, PalCrate, 0);
        }
        if (!weight && pal_goes(m, zox_getv(goal, LevelRest), 0.2f)) {
            return;
        }
        const entity plate = pal_switch(m, section, 0);
        if (plate && pal_goes(m, zox_getv(plate, LevelRest), 0.2f)) {
            return;
        }
    }
    const entity character = zox_get_link(world, zox_players[0], CharacterLink);
    if (zox_valid(character)) {
        const float3 at = zox_getv(character, Position3D);
        if (!pal_goes(m, (float3) { at.x, at.y - zox_getv(character, Bounds3D).y, at.z }, pal_follows)) {
            m->way = at;
            m->close = 100;     // it looks after them
        }
    }
}

void pal_think_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(Position3D);
    zox_sys_in(Bounds3D);
    zox_sys_out(PalThought);
    zox_sys_out(PalWay);
    zox_sys_out(PalNear);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(Position3D, position);
        zox_sys_i(Bounds3D, half);
        zox_sys_o(PalThought, thought);
        zox_sys_o(PalWay, way);
        zox_sys_o(PalNear, close);
        if (zox_current_time - thought->value < pal_thinks) {
            continue;
        }
        thought->value = zox_current_time;
        pal_mind m = { world, e, position->value, way->value, close->value };
        m.feet.y -= half->value.y;
        pal_decides(&m);
        way->value = m.way;
        close->value = m.close;
    }
    zox_sys_on_end();
} zoxd_system(pal_think_system);

// walks the way it's made up its mind to, slower as it gets there; one that gets nowhere hops
void pal_walk_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    init_delta_time();
    zox_sys_begin();
    zox_sys_in(Position3D);
    zox_sys_in(Velocity3D);
    zox_sys_in(PalWay);
    zox_sys_in(PalNear);
    zox_sys_out(MoveDirection);
    zox_sys_out(FaceDirection);
    zox_sys_out(PalStalled);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(Position3D, position);
        zox_sys_i(Velocity3D, velocity);
        zox_sys_i(PalWay, way);
        zox_sys_i(PalNear, close);
        zox_sys_o(MoveDirection, move);
        zox_sys_o(FaceDirection, face);
        zox_sys_o(PalStalled, stuck);
        const float3 to = { way->value.x - position->value.x, 0, way->value.z - position->value.z };
        const float away = float3_length(to);
        if (away > 0.05f) {
            face->value = float3_scale(to, 1 / away);
        }
        if (away < close->value) {
            move->value = float3_zero;
            stuck->value = 0;
            continue;
        }
        move->value = float3_scale(to, fminf(1, 0.3f + away) / fmaxf(away, 0.01f));
        const float speed = hypotf(velocity->value.x, velocity->value.z);
        stuck->value = speed < 0.3f ? stuck->value + (float) delta_time : 0;
        if (stuck->value > pal_stall_time) {
            stuck->value = 0;
            zox_add(e, TriggerJump);
        }
    }
    zox_sys_on_end();
} zoxd_system(pal_walk_system);
