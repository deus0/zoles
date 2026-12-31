// what a robot does besides the engine's own: E or a pad's B grabs
static void spawn_actions_zoles(ecs* world) {
    add_input_action(world, zox_id(ActionGrab), 1, 0);
    bind_key(world, zox_id(MapGameplay), zox_id(ActionGrab), zox_key_e);
    bind_button(world, zox_id(MapGameplay), zox_id(ActionGrab), zox_btn_b);
}
