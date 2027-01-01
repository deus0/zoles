zox_tag(ActionGrab);            // a button: picks up what's ahead, or puts it down
zox_tag(PortalGun);             // a robot's skill, one for each of its portals
zoxc_color_rgb(GunBand);        // on a robot's skeleton till it has its gun in its hand: the band's colour on it (sys/gun.c)
zoxc_float3(PalSaw);            // where a pal last saw this
zoxc_byte(Robot);               // either of them, which: 0 the first
// on a pal, the robot nobody plays (sys/pal.c)
zox_tag(Pal);
zoxc_double(PalThought);        // when it last made up its mind, the engine's time
zoxc_float3(PalWay);            // where it walks to now, on the ground
zoxc_float(PalNear);            // metres off that it's there
zox_tag(PalCrate);              // pal -> the crate it's after
zoxc_byte(PalTries);            // times it's thought of the crate at its hands and not had it in them
zoxc_float(PalStalled);           // seconds it's walked and got nowhere

// what a robot's been told to do, one after another (sys/friend.c): by a program, by its friend (a ping), or by a level's play
#define friend_orders_most 40
typedef struct {
    char words[friend_orders_most][64];
    int count;
    double began;                   // when it began the first of them
    entity puts;                    // what it let go of
    byte tries;
    double stood;                   // when it stood still, to put something down
    byte step;
    byte which;                     // 0 or 1: its place, a play's a or b
    byte synced;                    // the syncs it has come to
    char did[96], how[48];
} friend_mind;
zoxc(PalOrders, friend_mind);
zoxc_int(OrdersRead);               // on a pal a program plays: bytes of its file so far
// a level played by its file (--plays, sys/play.c)
enum { play_waits, play_goes, play_solves, play_fails };
zoxc_byte(PlayState);
zoxc_double(PlayBegan);
zoxc_int(PlayPart);              // the one they're at, of a play made of others
zoxc_double(PlayIdle);           // since when neither had an order
typedef struct {
    char name[32];
    float3 at;                      // where its level is in the one that's played
} play_piece;
zox_tag(PalFailed);                 // an order of its play didn't work out
// a realm's progress (sys/progress.c), what's done in it
zox_tag(ProgressLink);              // realm -> it
zox_tag(GunsFound);                 // its robots have their portal guns
zoxc_byte(ChambersDone);            // a bit for each
// the level a realm goes to next, its old one gone and this one being built (sys/travel.c)
typedef struct {
    char value[32];
    byte waits;                     // its level's spawned
} travels_to;
zoxc(TravelsTo, travels_to);
zox_tag(ActionPing);                // a button: sends the pal to what's looked at

zox_tag(MenuScene);             // what's behind the main menu, its builds its children

static void zox_components_zoles(ecs* world) {
    zoxd_tag(MenuScene);
    zoxd(PalOrders);
    zoxd_int(OrdersRead);
    zoxd_tag(PalFailed);
    zoxd_byte(PlayState);
    zoxd_double(PlayBegan);
    zoxd_int(PlayPart);
    zoxd_double(PlayIdle);
    zoxd_tag(GunsFound);
    zoxd_byte(ChambersDone);
    zoxd_nf_link(ProgressLink);
    zox_add(zox_id(GunsFound), Saved);
    zox_add(zox_id(ChambersDone), Saved);
    zoxd(TravelsTo);
    zoxd_tag(ActionPing);
    zoxd_tag(ActionGrab);
    zoxd_tag(PortalGun);
    zoxd_color_rgb(GunBand);
    zoxd_float3(PalSaw);
    zoxd_byte(Robot);
    zoxd_tag(Pal);
    zoxd_double(PalThought);
    zoxd_float3(PalWay);
    zoxd_float(PalNear);
    zoxd_nf_link(PalCrate);
    zoxd_byte(PalTries);
    zoxd_float(PalStalled);
}
