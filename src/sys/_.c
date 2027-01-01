#include "progress.c"
#include "start.c"
#include "pal.c"
#include "gun.c"
#include "play.c"
#include "travel.c"

static void zox_systems_zoles(ecs* world) {
    zox_system_immediate(
        progress_system,
        zoxp_writable,
        0
    );
    zox_disable(zox_id(progress_system));
    // main thread: it spawns
    zox_system_1(
        zoles_start_system,
        zoxp_spawn,
        [in] players.PlayerState,
        [none] players.Player
    );
    // main thread: it spawns
    zox_system_1(
        robot_gun_system,
        zoxp_spawn,
        [in] zoxgame.GunBand
    );
    // main thread: it gives orders, which are read and written there
    zox_system_1(
        play_system,
        zoxp_spawn,
        [out] zoxgame.PlayState,
        [out] zoxgame.PlayBegan,
        [out] zoxgame.PlayPart,
        [out] zoxgame.PlayIdle
    );
    // main thread: a level goes and another's spawned
    zox_system_1(
        zoles_travel_system,
        zoxp_spawn,
        [out] zoxgame.TravelsTo
    );
    // main thread: one told to says things and shoots
    zox_system_1(
        pal_think_system,
        zoxp_spawn,
        [in] transforms3.Position3D,
        [in] transforms3.Bounds3D,
        [out] zoxgame.PalThought,
        [out] zoxgame.PalWay,
        [out] zoxgame.PalNear,
        [none] zoxgame.Pal
    );
    zox_system(
        pal_walk_system,
        zoxp_update,
        [in] transforms3.Position3D,
        [in] physics3.Velocity3D,
        [in] zoxgame.PalWay,
        [in] zoxgame.PalNear,
        [out] characters3.MoveDirection,
        [out] characters3.FaceDirection,
        [out] zoxgame.PalStalled,
        [none] zoxgame.Pal
    );
}
