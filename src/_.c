// zoles: two small robots from an office through seven chambers of portals, plates and crates to a hub. One is played and the other a pal, or two play side by side
//  - the chambers are node graphs (res/graphs, doc/modules/levels.md in the engine), what's in them is the engine's levels, portals and hands
//  make run
#include "set/_.c"
#include "com/_.c"
#include "set/colors.c"
#include "ins/_.c"
#include "sys/_.c"
#include "eve/_.c"
#include "dbg/_.c"
#ifdef zox_tests
#include "tst/_.c"
#endif

static void process_launch_zoles(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        char* argv[3];
        if (launch_argument(world, it->entities[i], zox_lookup(world, "zoxgame"), argv)) {
            zoles_plays = 1;
            if (!strcmp(argv[1], "--alone")) {
                zoles_alone = 1;
            } else if (!strcmp(argv[1], "--level")) {
                snprintf(zoles_level, sizeof(zoles_level), "%s", argv[2]);
            } else if (!strcmp(argv[1], "--friend")) {
                snprintf(zoles_friend, sizeof(zoles_friend), "%s", argv[2]);
            } else if (!strcmp(argv[1], "--plays")) {
                zoles_scripted = 1;
                spawn_play(world);
            } else if (!strcmp(argv[1], "--says")) {
                zoles_says_to(world, argv[2]);
            }
        }
    }
}

void import_zoxgame(ecs* world) {
    zox_module(zoxgame);
    game_name = "zoles";
    zox_launch_help("Game", "        --play              straight in, no menu, as each of these does\n"
        "        --alone             one robot, no pal\n"
        "        --level <name>      another level of res/graphs: a chamber (office), one puzzle (office_1), gallery\n"
        "        --plays             both robots play that level by themselves, by res/plays/<level>.play\n"
        "        --friend <file>     the pal goes by the orders written there, what it senses is written to <file>.sees\n"
        "        --says <file>       what's going on written there, for play from a script\n");
    static const char* launch_args[] = { "--play", "--alone", "--level", "--says", "--friend", "--plays" };
    spawn_launch_args(world, zox_lookup(world, "zoxgame"), launch_args, 6);
    zox_on_add(process_launch_zoles, [none] args.ArgInvoke);
#ifdef zox_tests
    zox_tsts_zoles();
#endif
    zox_game_camera_mode = zox_camera_state_first_person;
    air_friction3 = zoles_air_friction;
    add_touch_button(world, (TouchButton) { .click = { &button_event_jump }, .corner = float2_bottom_right, .graph = texture_graph_arrow });
    portal_snap = 0;        // they open where they're shot
    render_sun_light = float3_single(0.55f);
    render_ambient_light = float3_single(0.55f);
    main_menu_camera_position = float3_add(menu_scene_at, menu_camera_at);
    main_menu_camera_rotation = builder_rotation(menu_camera_turn);
    main_menu_alignment = zox_alignment_left;
    main_menu_anchor = (float2) { 0.06f, 0.5f };
    zox_components_zoles(world);
    zoles_color_roles(world);
    spawn_actions_zoles(world);
    zox_systems_zoles(world);
    zox_events_zoles(world);
    zox_debug_zoles(world);
}

// It shows a room with a pit across it, a light panel on each side and a robot beside you
