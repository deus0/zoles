# Assets

Every model of zoles: what there is, what's next and how it should look. A model is a graph file, made of parts that are files of their own
(the engine's `doc/modules/builder.md`). What all games can use is in `zox/res/graphs/poly`, what is only zoles' in `src/res/graphs`.

## How it looks

Modern sci-fi, a little more real than Portal and a little less cute, still a little cute. Clean, used, made by engineers.

- **It has to work.** What moves shows what moves it: a piston, a rail, a hinge, a motor. What has power shows where it comes in. What's heavy stands on something
- **Big, middle, small**: one clear shape from across the room, panels and seams close by, bolts and wear at arm's length
- **Light means something**: a realm has two lights, across the colour wheel from each other. One is on (`signal`), the other waits (`counter`). A plate's says who
  presses it. Nothing glows only to look good
- **No colour is ours**: each new realm has its own, portals, gates and robots too (`src/set/colors.c`). What stays is the contrast: lights bright and vivid, shells
  pale, concrete grey with a tint
- **No two games alike**: gates, doorways, robots, guns, desks and lamps are by the realm's seed. Within a chamber what's the same thing looks the same
- **Few materials**: pale shell, dark metal, rubber where it's touched or bent, one colour of the thing itself
- **Textures**: paint with chips and scuffs, brushed steel, rubber, wood, cloth (`zox/res/graphs/textures`). Pale ones, coloured by what they're on
- Edges are beveled, nothing real has a sharp one

## Chambers

| # | Model | For | File | State |
| :--- | :--- | :--- | :--- | :--- |
| 1 | Pressure plate | the core of a puzzle | `pressure_plate` | made, in use: its light says who presses it |
| 2 | Chamber door | its answer | `gate_leaf`, `gate_frame` | made, in use: they fit any doorway, 1.6 to 2 wide and 2.2 to 2.6 high here |
| 3 | Ceiling light | every chamber | `ceiling_light` | made, in use: gap, lift, the hub |
| 4 | Lift platform | the lift puzzle | `lift_platform`, `lift_frame` | made, in use |
| 5 | Observation camera | someone watches | `camera` | made, in use: every chamber |
| 6 | Wall monitor | the story | `wall_monitor` | made, in use by every exit |
| 7 | Mechanical wall panel | walls that could move | `wall_panel` | made, to place |
| 8 | Observation window | a room behind a chamber | `observation_window` | made, in use: the hub |
| 9 | Energy bridge emitter | puzzles to come | `bridge_emitter` | made; a bridge to walk on is to come |
| 10 | Office workstation | the office at the start | `workstation` | made, in use: `office_desk`, six in the office |

## The chambers' own

Seen in play, not yet given their last materials.

| For | Files |
| :--- | :--- |
| The hub | `hub_arch`, `lamp_done`, `cabin` (the lift between levels) |
| Rooms | `chamber_room` and `chamber_wall`, dressed by `office_room`, `lab_room`, `cake_room` and their `_wall`, `_block`, `_leaf` |
| The office | `wall_button`, `mail_box`, `mail_red`, `mail_blue`, `gun_stand` |
| The laboratory | `lab_panel`, `lab_bars`, `turret`, `field_ring`, `shutter` |
| Food | `egg`, `yolk`, `flour`, `batter`, `batter_dark`, `sponge`, `sponge_dark`, `dye`, `candle`, `iced_cake` |
| Machines | `cracker`, `mixer`, `oven`, `icer`, `machine_glow`, `recipe_board`, `dye_board` |
| The party | `party_table`, `party_banner`, `balloons` |

## Robots

| Model | File | State |
| :--- | :--- | :--- |
| Robot, two told apart at a glance | `robot`, of `robot_head` to `robot_foot` | made, in use |
| Portal gun | `portal_gun` | made, in use |

What a robot is, so that it makes sense:

- **A person's size and build**: 1.6 metres, legs half of it. Desks and doors are made to fit one
- **Frame, then shell**: dark bones, motors and cables, with pale plates over them that stop short of each joint so it can bend
- **A motor at each joint**: a drum across the elbow, the knee, the shoulder, as wide as the load it turns. A ball only at the hip, the neck and the wrist
- **Pistons** on the shin and forearm, where legs push and hands hold. Cables loop at the neck and waist, long enough for the furthest they turn
- **Weight low**: a battery in the back, wide feet with rubber soles, a waist narrower than the chest
- **A head to read**: a dark visor with one or two eyes behind it, an antenna or an ear that leans. That is what keeps it cute
- **Two of them**: the same frame, another shell. One rounder with one eye, one narrower with two, in the realm's two lights

## Props

| Model | File | State |
| :--- | :--- | :--- |
| Cake, telephone, desk, keyboard, monitor, chair | `cake`, `telephone`, `desk`, `keyboard`, `monitor`, `chair` | made, in use |
| Column, tree, street lamp, fountain, courtyard | `column`, `tree`, `street_lamp`, `fountain`, `courtyard` | made, samples of the engine |
| Crate | `crate` | made, in use |

## Pictures

`out/models/<name>.png`, and `<name>_graph.png`, its nodes.
