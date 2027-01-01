#include "level.c"
#include "menu.c"
#include "actions.c"
#include "ping.c"

static void zox_events_zoles(ecs* world) {
    zox_on_add(game_ui_players_ready_event, [none] players.PlayersReady);
    zox_on_add(zoles_realm_event, [none] realms.Realm, [none] core.Generating);
    zox_on_add(zoles_boot_event, [in] games.GameState, [none] games.Game, [none] core.Dirty);
    zox_on_add(zoles_menu_event, [none] huds.MenuMain);
    zox_on_add(zoles_player_event, [in] players.PlayerState, [none] players.Player, [none] core.Dirty);
    zox_on_add(zoles_goal_event, [in] levels.LevelSection, [none] levels.SwitchAll, [none] levels.SwitchOn);
    zox_on_add(zoles_portal_event, [none] inputs.ActionPrimary, [none] inputs.KeyDown);
    zox_on_add(zoles_portal2_event, [none] inputs.ActionUse, [none] inputs.KeyDown);
    zox_on_add(zoles_grab_event, [none] zoxgame.ActionGrab, [none] inputs.KeyDown);
    zox_on_add(zoles_ping_event, [none] zoxgame.ActionPing, [none] inputs.KeyDown);
    zox_on_add(zoles_told_event, [none] levels.LevelTells, [none] levels.SwitchOn);
    zox_on_add(zoles_traversed_event, [in] transforms3.Position3D, [in] transforms3.Rotation3D, [none] zoxgame.Pal, [none] portals.PortalTraversed);
    zox_observe_disabled(progress_asked, EcsOnSet, [in] saves.FolderPath, [none] realms.Realm);
    zox_observe_disabled(progress_goes, EcsOnRemove, [none] realms.Realm);
}
