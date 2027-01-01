// a robot, a person's size: doors, desks and chairs are made to fit one, and a portal's two metres high
#define robot_radius 0.3f           // metres
#define robot_height 1.6f
#define robot_mass 55               // kg
#define robot_reach 1.3f            // metres it picks a crate up from
#define zoles_air_friction 0.1f     // the air's drag: thin, a fling keeps its speed over a pit (the engine's own is 1)
// its level's file, another by --level
static char zoles_level[32] = "hub";
// straight into its level, no menu (--level and the rest do too)
static byte zoles_plays = 0;
// one on their own, no pal beside them (--alone)
static byte zoles_alone = 0;
// someone else plays the pal by this file and the one beside it (--friend, sys/friend.c)
static char zoles_friend[256] = "";
// both robots play the level by its file of moves, res/plays/<level>.play (--plays, sys/friend.c)
static byte zoles_scripted = 0;
#define zoles_chambers_count 3
