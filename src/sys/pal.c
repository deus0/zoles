/*
The pal: a robot nobody plays that helps the one somebody does

It makes up its mind a few times a second, by the chamber they're in (the first whose last plate isn't on):
 1. a plate that needs a crate has none: it fetches one it can get to and puts it there
 2. it can get to the last plate: it waits on it
 3. a plate anyone can press, not held by someone else: it stands on it
 4. else it follows the player
Before all that: a plate it's on is held for as long as the player would be shut in without it, and one that lets them out is gone to.
What it walks to it has to get to with its own plate let go of: a door that holds open is shut by then.
It gets about by the level's own ways, and through whatever portals are open: with nobody to tell it to (friend.c) it opens none itself.
*/
#define pal_thinks 0.25f            // seconds between
#define pal_follows 1.6f            // metres from its player it stops at
#define pal_grabs 0.62f             // metres from a crate's middle it takes hold of it
#define pal_grab_tries 10           // thoughts it gives its hands to get hold of a crate, then it goes round it a bit
#define pal_round_tries 4
#define pal_carries_turn 0.35f       // radians it's ahead of its facing at most, carrying
#define pal_stall_time 1.2f         // seconds before it jumps

// a pal making up its mind
typedef struct {
    ecs* world;
    entity e;
    float3 feet;
    float3 way;
    float close;
    entity holds;       // the plate it's on, off once it goes
} pal_mind;

static float pal_across(float3 a, float3 b) {
    return hypotf(a.x - b.x, a.z - b.z);
}

// walks to a place, if there's a way: in at a portal once it's in front of it
static byte pal_goes(pal_mind* m, float3 to, float close) {
    const level_path path = level_path_find_with(m->world, m->feet, to, m->holds, 0);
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
    entity found = 0, on = 0;
    zox_each_begin(LevelSwitch);
        if (zox_has(e, SwitchAll) || zox_getv(e, LevelSection) != section || !zox_has(e, SwitchCrate) != !crate) {
            continue;
        }
        const float3 half = zox_getv(e, Bounds3D);
        const float3 at = zox_getv(e, LevelRest);
        const byte mine = fabsf(at.x - m->feet.x) < half.x && fabsf(at.z - m->feet.z) < half.z && fabsf(at.y - m->feet.y) < 0.5f;
        if (mine && !crate) {
            on = e;             // it stays on that one
        } else if (!zox_has(e, SwitchOn) && !zox_has(e, SwitchTold) && !zox_has(e, LevelButton)) {
            found = e;
        }
    zox_each_end();
    return on ? on : found;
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
        const level_path path = level_path_find_with(world, m->feet, pal_crate_feet(world, e), m->holds, 0);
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

// a plate one has to stay on for it to do anything
static byte pal_plate_held(ecs* world, entity e) {
    return !zox_has(e, SwitchAll) && !zox_has(e, SwitchCrate) && !zox_has(e, SwitchStays) && !zox_has(e, SwitchTold) && !zox_has(e, LevelButton) &&
        !zox_valid(zox_get_link(world, e, LevelKindLink));
}

// the one it's on
static entity pal_plate_under(const pal_mind* m) {
    ecs* world = m->world;
    entity found = 0;
    zox_each_begin(LevelSwitch);
        const float3 at = zox_getv(e, LevelRest), half = zox_getv(e, Bounds3D);
        if (pal_plate_held(world, e) && zox_has(e, SwitchOn) && level_over(at, half, m->feet, 0)) {
            found = e;
        }
    zox_each_end();
    return found;
}

// can the player get to it, or on to the last plate, with a switch on or off
static byte pal_player_gets(const pal_mind* m, float3 player, entity goal, entity sw, byte on) {
    ecs* world = m->world;
    return level_path_find_with(world, player, m->feet, sw, on).found ||
        (goal && level_path_find_with(world, player, zox_getv(goal, LevelRest), sw, on).found);
}

// the player's shut in, or would be: it holds the plate that lets them out. 0 they're not, or nothing it can get to does
static byte pal_lets_out(pal_mind* m, entity goal) {
    ecs* world = m->world;
    const entity character = zox_get_link(world, zox_players[0], CharacterLink);
    if (!zox_valid(character)) {
        return 0;
    }
    float3 player = zox_getv(character, Position3D);
    player.y -= zox_getv(character, Bounds3D).y;
    if (pal_player_gets(m, player, goal, m->holds, 0)) {
        return 0;
    }
    if (m->holds && pal_player_gets(m, player, goal, m->holds, 1)) {
        m->way = zox_getv(m->holds, LevelRest);
        m->close = 0.2f;
        return 1;
    }
    byte goes = 0;
    zox_each_begin(LevelSwitch);
        const byte button = zox_has(e, LevelButton);
        if (goes || zox_has(e, SwitchOn) || !(button || pal_plate_held(world, e)) || !pal_player_gets(m, player, goal, e, 1)) {
            continue;
        }
        const float3 at = zox_getv(e, LevelRest);
        if (!button) {
            goes = pal_goes(m, at, 0.2f);
        } else if (pal_goes(m, pal_short_of(m, at), 0.1f) || pal_across(m->feet, at) < pal_pushes_from) {
            char words[64];
            snprintf(words, sizeof(words), "push %.2f %.2f %.2f", at.x, at.y, at.z);
            goes = friend_told(friend_mind_of(world, m->e), words);
        }
    zox_each_end();
    return goes;
}

static void pal_decides(pal_mind* m) {
    ecs* world = m->world;
    if (friend_decides(m)) {
        return;
    }
    m->holds = pal_plate_under(m);
    const entity goal = pal_goal(world);
    if (pal_lets_out(m, goal)) {
        return;
    }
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
        pal_mind m = { world, e, position->value, way->value, close->value, 0 };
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
        byte turned = 1;
        if (away > 0.2f) {      // not to a place it stands on
            const float3 wants = float3_scale(to, 1 / away);
            // with its hands full it turns no faster than what's in them comes round with it, and walks on once it has
            const float3 faces = float4_rotate_float3(zox_getv(e, Rotation3D), float3_forward);
            const float off = atan2f(wants.x * faces.z - wants.z * faces.x, wants.x * faces.x + wants.z * faces.z);
            if (fabsf(off) > pal_carries_turn && body_held(world, e)) {
                const float4 some = quaternion_from_axis_angle(float3_up, off > 0 ? pal_carries_turn : -pal_carries_turn);
                face->value = float4_rotate_float3(some, (float3) { faces.x, 0, faces.z });
                turned = 0;
            } else {
                face->value = wants;
            }
        }
        if (away < close->value || !turned) {
            move->value = float3_zero;
            stuck->value = 0;
            continue;
        }
        move->value = float3_scale(to, fminf(1, 0.3f + away) / fmaxf(away, 0.01f));
        const float speed = hypotf(velocity->value.x, velocity->value.z);
        stuck->value = speed < 0.3f ? stuck->value + (float) delta_time : 0;
        if (stuck->value > pal_stall_time) {
            stuck->value = 0;
            if (!body_held(world, e)) {     // up against what it puts that on, it isn't stuck
                zox_add(e, TriggerJump);
            }
        }
    }
    zox_sys_on_end();
} zoxd_system(pal_walk_system);
