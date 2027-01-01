// a robot that goes by its own mind and by orders (sys/pal.c)
static void robot_to_pal(ecs* world, entity e, float3 place, byte which) {
    zox_add(e, Pal);
    zox_setv(e, PalThought, 0);
    zox_setv(e, PalWay, place);
    zox_setv(e, PalNear, 0.2f);
    zox_setv(e, PalTries, 0);
    zox_setv(e, PalStalled, 0);
    zox_setv(e, PalOrders, ((friend_mind) { .which = which }));
    if (zoles_friend[0]) {
        zox_setv(e, OrdersRead, 0);
    }
}

// the second robot, played by nobody
static entity spawn_pal(ecs* world, entity realm, float3 place) {
    const entity e = spawn_robot(world, 0, realm, place, 1);
    robot_to_pal(world, e, place, 1);
    return e;
}
