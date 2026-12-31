// a robot, small: a portal's two blocks high for one
#define robot_radius 0.3f           // metres
#define robot_height 1.2f
#define robot_mass 30               // kg
#define robot_reach 1.0f            // metres it picks a crate up from
#define zoles_air_friction 0.1f     // the air's drag: thin, a fling keeps its speed over a pit (the engine's own is 1)
// its level's file, another by --level
static char zoles_level[32] = "chambers";
// one on their own, no pal beside them (--alone)
static byte zoles_alone = 0;
// someone else plays the pal by this file and the one beside it (--friend, sys/friend.c)
static char zoles_friend[256] = "";
