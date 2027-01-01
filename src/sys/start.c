// a player that's loading starts once the level's there, each at a place of its own in its first chamber. The first has a pal beside
//  them when nobody else plays, on the second place
static byte zoles_starts(ecs* world, float3* places) {
    byte built = 0, count = 0;
    zox_each_begin(LevelBuilt);
        built |= zox_has(e, Level);
    zox_each_end();
    byte first = 255;
    zox_each_begin(LevelSpawn);
        first = zox_getv(e, LevelSection) < first ? zox_getv(e, LevelSection) : first;
    zox_each_end();
    zox_each_begin(LevelSpawn);
        if (zox_getv(e, LevelSection) == first && count < 2) {
            places[count++] = zox_getv(e, Position3D);
        }
    zox_each_end();
    return built && count == 2;
}

void zoles_start_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(PlayerState);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(PlayerState, state);
        float3 places[2];
        if (state->value != zox_player_state_loading || zox_valid(zox_get_link(world, e, CharacterLink)) || !zoles_starts(world, places)) {
            continue;
        }
        const entity realm = zox_get_link(world, zox_get_parent(world, e), RealmLink);
        const byte which = get_player_index(e);
        zoles_tells_done(world, realm);
        const entity robot = spawn_robot(world, e, realm, places[which % 2], which);
        if (zoles_scripted) {
            zox_setv(robot, Behaviour, zox_behaviour_idle);     // not by its player's hands
            robot_to_pal(world, robot, places[which % 2], which);
        }
        if (players_playing < 2 && !zoles_alone) {
            spawn_pal(world, realm, places[1]);
        }
        zox_setv(e, PlayerStateTarget, zox_player_state_play_trigger);
    }
    zox_sys_on_end();
} zoxd_system(zoles_start_system);
