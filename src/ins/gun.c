// a robot's gun in its hand: it points ahead (HoldsAhead). band: a ring on it, its robot's colour. seed: each robot's is its own
static entity spawn_robot_gun(ecs* world, entity hand, color_rgb band, int seed) {
    char name[64];
    snprintf(name, sizeof(name), "portal_gun band=%i,%i,%i seed=%i", band.r, band.g, band.b, seed);
    const entity e = spawn_build(world, hand, name, zox_getv(hand, Position3D), quaternion_identity);
    // from its wrist to the middle of the hand, a little ahead
    const float4 turn = hand_turn_ahead();
    const float3 off = float4_rotate_float3(turn, (float3) { 0, 0, 0.03f });
    zox_setv(e, LocalPosition3D, float3_add(off, ((float3) { 0, -0.05f * robot_height, 0 })));
    zox_setv(e, LocalRotation3D, turn);
    return e;
}
