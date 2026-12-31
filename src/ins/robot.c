// a polyrobot: the bear's skeleton in a shell, a round head with a lit visor, bolts for ears and an aerial, dark joints showing between
enum { robot_shell, robot_plate, robot_joint, robot_light, robot_bolt };    // its tints, in capsule_look's places

static const capsule_look robot_looks[] = {
    { capsule_chest, 0, robot_shell, 0, { 0, 0.34f, 0 }, 0.14f, 0.32f },
    { capsule_chest, 0, robot_plate, 0, { 0, 0.35f, 0.05f }, 0.105f, 0.22f },
    { capsule_chest, 0, robot_light, 0, { 0, 0.37f, 0.148f }, 0.024f, 0.048f },     // a lamp on its chest
    { capsule_chest, 0, robot_joint, 0, { 0, 0.35f, -0.14f }, 0.06f, 0.2f },        // a pack
    { capsule_chest, 0, robot_joint, 0, { 0, 0.47f, 0 }, 0.06f, 0.12f },            // its neck
    { capsule_hips, 0, robot_joint, 0, { 0, 0.23f, 0 }, 0.1f, 0.2f },
    { capsule_head, 0, robot_shell, 0, { 0, 0.72f, 0 }, 0.25f, 0.5f },
    { capsule_head, 1, robot_joint, 0, { 0.05f, 0.72f, 0.14f }, 0.135f, 0.27f },    // its visor, and eyes lit in it
    { capsule_head, 1, robot_light, 0, { 0.08f, 0.73f, 0.262f }, 0.03f, 0.085f },
    { capsule_head, 1, robot_bolt, 0, { 0.25f, 0.73f, 0 }, 0.055f, 0.11f },
    { capsule_head, 1, robot_joint, 0, { 0.29f, 0.73f, 0 }, 0.03f, 0.06f },
    { capsule_head, 0, robot_bolt, 0, { 0, 1.0f, 0 }, 0.014f, 0.14f },              // its aerial
    { capsule_head, 0, robot_light, 0, { 0, 1.08f, 0 }, 0.032f, 0.064f },
    { capsule_shoulder, 1, robot_bolt, 0, { 0.145f, 0.42f, 0 }, 0.052f, 0.104f },
    { capsule_upper, 1, robot_joint, 0, { 0.15f, 0.345f, 0 }, 0.03f, 0.2f },
    { capsule_fore, 1, robot_shell, 0, { 0.157f, 0.205f, 0 }, 0.046f, 0.17f },
    { capsule_hand, 1, robot_bolt, 0, { 0.16f, 0.1f, 0 }, 0.05f, 0.1f },
    { capsule_thigh, 1, robot_joint, 0, { 0.07f, 0.19f, 0 }, 0.036f, 0.18f },
    { capsule_calf, 1, robot_shell, 0, { 0.07f, 0.1f, 0 }, 0.054f, 0.15f },
    { capsule_foot, 1, robot_bolt, 1, { 0.07f, 0.045f, 0.03f }, 0.05f, 0.18f },
};
// one's shell each
static const color_rgb robot_shells[] = { { 235, 130, 70 }, { 70, 170, 190 } };

// a robot with its two portal guns. player: 0 a pal. A player's own head is hidden from its own eyes alone
static entity spawn_robot(ecs* world, entity player, entity realm, float3 place, byte which) {
    const float3 at = { place.x, place.y + robot_height * 0.5f + 0.02f, place.z };
    const entity e = spawn_walker(world, player, realm, 0, at, robot_radius, robot_height);
    const capsule_design design = { robot_looks, sizeof(robot_looks) / sizeof(*robot_looks),
        { robot_shells[which % 2], { 225, 225, 220 }, { 45, 48, 58 }, { 130, 240, 250 }, { 150, 155, 165 } } };
    spawn_capsule_body_design(world, e, robot_height, robot_mass, &design, 0, player ? zox_get_link(world, player, CameraLink) : 0);
    zox_setv(e, LevelRest, at);
    for (byte slot = 0; slot < 2 && player; slot++) {
        const entity gun = spawn_user_skill(world, e, prefab_skill_portal);
        zox_add(gun, PortalGun);
        zox_setv(gun, PortalSlot, slot);
    }
    return e;
}
