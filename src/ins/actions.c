// what a robot does besides the engine's own: E or a pad's B grabs and pushes, Q or its left bumper sends the pal
static void spawn_actions_zoles(ecs* world) {
    add_input_action(world, zox_id(ActionGrab), 1, 0);
    bind_key(world, zox_id(MapGameplay), zox_id(ActionGrab), zox_key_e);
    bind_button(world, zox_id(MapGameplay), zox_id(ActionGrab), zox_btn_b);
    add_input_action(world, zox_id(ActionPing), 1, 0);
    bind_key(world, zox_id(MapGameplay), zox_id(ActionPing), zox_key_q);
    bind_button(world, zox_id(MapGameplay), zox_id(ActionPing), zox_btn_lb);
}
