// What's behind the main menu: a desk in a corner of concrete with a cake on it. The models are the engine's (res/graphs/poly), its room our own
static const float3 menu_scene_at = { 0, 0, 500 };      // away from the levels, both can be there at once
static const float3 menu_camera_at = { 0.05f, 1.3f, -0.78f };
static const float3 menu_camera_turn = { -26, 180, 0 };
static const struct { const char* build; float3 at; float turn; } menu_things[] = {
    { "menu_room", { 0, 0, 0 }, 0 },
    { "desk width=2 board=150,120,80", { 0, 0, 0 }, 0 },
    { "cake cover=1", { -0.26f, 0.74f, 0.05f }, 0 },
    { "telephone", { -0.72f, 0.74f, 0.12f }, 24 },
    { "keyboard", { 0.2f, 0.74f, -0.2f }, -9 },
};

entity spawn_menu_scene(ecs* world) {
    const entity e = zox_new();
    set_ZoxName(world, e, "menu_scene");
    zox_add(e, MenuScene);
    for (size_t i = 0; i < sizeof(menu_things) / sizeof(*menu_things); i++) {
        spawn_build(world, e, menu_things[i].build, float3_add(menu_scene_at, menu_things[i].at), builder_rotation((float3) { 0, menu_things[i].turn, 0 }));
    }
    return e;
}
