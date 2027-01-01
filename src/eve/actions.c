// a player's portal guns: each button shoots its own portal
static void zoles_shoot(iter* it, byte slot) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        const entity character = player3_acts_with(world, get_input_action_player(world, it->entities[i]));
        if (character) {
            zoles_shoot_slot(world, character, slot);
        }
    }
}

static void zoles_portal_event(iter* it) {
    zoles_shoot(it, 0);
}

static void zoles_portal2_event(iter* it) {
    zoles_shoot(it, 1);
}

static void zoles_grab_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        const entity character = player3_acts_with(world, get_input_action_player(world, it->entities[i]));
        // a button ahead first, but not with its hands full
        if (character && (body_held(world, character) || !level_button_push(world, character, robot_reach))) {
            body_pick_or_put(world, character, robot_reach);
        }
    }
}

// a pal's come out of a portal: straight on out of it, where it was going is on the other side
static void zoles_traversed_event(iter* it) {
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(Position3D);
    zox_sys_in(Rotation3D);
    for (int i = 0; i < it->count; i++) {
        zox_sys_i(Position3D, position);
        zox_sys_i(Rotation3D, rotation);
        zox_setv(it->entities[i], PalWay, float3_add(position->value, float4_rotate_float3(rotation->value, float3_forward)));
        zox_setv(it->entities[i], PalThought, zox_current_time);
    }
}
