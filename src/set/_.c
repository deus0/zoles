// a robot, a person's size: doors, desks and chairs are made to fit one, and a portal's two metres high
#define robot_radius 0.3f           // metres
#define robot_height 1.6f
#define robot_mass 55               // kg
#define robot_reach 1.3f            // metres it picks a crate up from
#define zoles_air_friction 0.1f     // the air's drag: thin, a fling keeps its speed over a pit (the engine's own is 1)
// its level's file, another by --level
static char zoles_level[32] = "chambers";
// straight into its level, no menu (--level and the rest do too)
static byte zoles_plays = 0;
// one on their own, no pal beside them (--alone)
static byte zoles_alone = 0;
// someone else plays the pal by this file and the one beside it (--friend, sys/friend.c)
static char zoles_friend[256] = "";
// the orders it has been given, and how it goes with them
#define friend_orders_most 16
typedef struct {
    char words[friend_orders_most][96];
    int count;
    long read;                      // bytes of its file so far
    double began;                   // when it began the first of them
    byte step;
    char did[128], how[48];
} friend_mind;
static friend_mind friend_orders;
