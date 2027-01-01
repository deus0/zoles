# To do

## To verify

Changed on 2026-12-31 and not checked since:

- [ ] The whole game played through from the hub (`--level hub --plays`): each puzzle alone is solved, the office and the laboratory joined too, the cake factory joined up to its sixth
- [ ] The suites since the chambers were made: lint (its style check names a few values set past a row in `eve/level.c`, `sys/start.c` and the engine's `turret.c`, and `play_system` on the main thread), `play_*`, `level_*` (`level_told`, `level_maker`, `level_field` are new), `zoles_level` (it took over 100 seconds before)
- [ ] What's done is saved and there again on Continue (`src/sys/progress.c`), never tried yet
- [ ] The ping's mark and word are seen in the game
- [ ] The laboratory and the cake factory looked at with their new materials
- [ ] No outlines through a portal with Post Processing off, looked at in the game
- [ ] Knocked over, a robot stands up again within seconds, in the game (`capsule_rises` has it in a test)
- [ ] The chambers played by hand by people, alone with the pal and two on one screen: robots have solved all 21
- [ ] A crate isn't lost from the hands by a fast turn of the mouse
- [ ] The air is thinner (`zoles_air_friction`): jumps go a little higher and further, nobody hops past a puzzle by it
- [ ] The engine's whole suites and a release build: lint, the builder's, the nodes' and the levels' suites have run

## Bugs

- [ ] Pal doesnt know how to get accross a bridge / platform
- [x] A portal on the ground and one on a wall: going through them can glitch you out of the map. One with their eye past the edge of a floor's
  fell by it, under the floor. `portal_traverse` has it now
- [x] Up against a wall you could see through it
- [ ] The pal can't step through a portal opened 30 cm over the floor, a player can
- [ ] The pal gives up on a long walk after 14 seconds when it's played by orders (`friend_gives_up`)
- [ ] The navigation of ai cannot see portals above ground level, like jumping etc

## Building

- [ ] Update the roof with textures using builder
- [x] A mesh builder for the grayboxing, like Unity's ProBuilder ([builder](../zox/doc/modules/builder.md)): shapes, extrudes, cuts, materials and
  textures by node graphs, put in a level with a `build` line. `--level gallery` shows the first concrete walls
- [ ] An editor for it: faces, edges and corners picked and pulled by hand. It's all in graph files today
- [ ] Rounded edges (bevels)
- [x] Concrete in the chambers, each a look of its own, and white tiles on what takes portals
- [x] Three chambers of seven puzzles each ([chambers](chambers.md)), in the place of the first seven rooms
- [x] The hub: it starts there, an arch to each chamber that opens as the one before it's done, a tick over those that are
- [x] What's done is saved, by the engine's journals (`src/sys/progress.c`)
- [ ] A shop or a vending machine in the hub
- [ ] More in the offices' and the laboratory's rooms: they're bare
- [ ] A black screen as it starts, about 20 seconds in a debug build: every room's light is baked in one frame. A room a frame, or the bake kept in a
  file, and something to look at meanwhile

## Tests

- [x] A test that each puzzle can be solved: two robots play it by its moves (`play_office_1` to `play_cake_7`)

## Neurals

The aim: the npcs solve puzzles by themselves, by brains of their own ([neurals](../zox/doc/modules/neurals.md)) and not by a written mind (`src/sys/pal.c`) or
orders (`res/plays`). It needs experiments first, so it's a task of its own, apart from the chambers.

Where steering is today, 16 neurons, 200 tries of each:

| How they got their weights | Got round a wall | Got out of a corner |
| :--- | :--- | :--- |
| Learnt alone from rewards, 2,000 walks | 106 | 47 |
| Set by hand, then improved over about 50,000 walks | 200 | 181 |
| No brain: the plain steering code | 200 | 200 |

For walls the size was enough and the learning was the weak part. More neurons alone are more weights to get wrong, and each layer more makes it react later. What holds
it back:

- It likely can't learn what only two senses together tell: xor is learnt 0 times of 10
- It senses too little: left, ahead and right. A doorway's sides feel like a wall, and even the improved brain was slow and dithered at doors
- It practises too little: 2,000 walks isn't much from nothing

In this order:

- [ ] Get xor learnt
- [ ] More looks around it, people told apart from walls
- [ ] Far more walks, the best of random changes kept: that has worked already
- [ ] Then 16, 32 and 64 neurons on the same walks, a fair test of whether a larger brain helps. More senses probably need one anyway
- [ ] The plain steering code is the one to beat: 200 of 200 at both, and it looked the most alive on film
- [ ] Then puzzles, the smallest first: a button, a plate held for another, a crate put on a plate. Each puzzle boots by itself and says if it's solved
  (`bash bsh/tool.sh level zoles office_1 --plays`), which an experiment can count by

## Models

- [x] Wire up the switches along ground/walls to the doors
- [ ] Make the cube a little bigger like portals/companion cube (just a good size, atm feels a bit tiny)

- [ ] Next: a new submodule of the engine, `models/poly`, by how Zeland generates its models, using what it can of the builder (shapes, cuts, normals,
  materials, baked light). The robots, the crates and the portal gun to start with ([plan](../zox/doc/plans/poly_models.md))

- [x] Gates between the chambers, by graphs (`gate_leaf`, `gate_frame`): two halves that part into the walls, their seam leaning through an eye
- [x] Gates made to fit their doorway, doorways of many sizes, and every realm in colours of its own
- [ ] The two robots always told apart by more than their colour: by seed they can come out close in shape
- [ ] Their eye lit by whether they're open, and other shapes of them (`ref/doors`: a round one, one of six sides with a glowing rim)
- [x] A portal gun in each robot's right hand (`portal_gun`, `src/ins/gun.c`), a ring on it its robot's colour
- [ ] Its light the colour of the portal it shot last, and a kick as it shoots

## Animations

- [ ] Start sitting down in office chair]
- [ ] Animate the switches when stepped on or cube placed


## Menu

- [x] A first one: the engine's menu on the left over a desk in a concrete corner, a cake, a telephone and a keyboard on it (`src/ins/menu.c`,
  `menu_room.graph`, the engine's `res/graphs/poly`). Stand ins, not the last art. `--play` goes straight in
- [ ] Its words plain, with no window round them, as in `ref/main menu`, and New Game straight in: it asks for a realm's name now
- [ ] A light that flickers, a chair, a flame that moves

## Looks

- [ ] An icon of its own, for the window, the taskbar and the program. An idea: a small robot halfway out of a portal

The realism of The Stanley Parable and Portal 2. Most of theirs is baked light, so light comes first, in this order:

- [x] Baked light in the builder, its first version: dark corners and the sun's shadows, worked out on the CPU when a wall is built (`bake light`)
- [ ] The rest of it: one bounce of light, and shadows from one build, or a room's walls, on another
  - textured walls take their light from vertex colours already, so the first version needs no new shader, only walls cut into smaller faces
  - lightmaps after, if it isn't sharp enough: they need a second set of uvs and a shader change
  - only for what doesn't move: doors, crates and robots need light of their own, and a light that moves isn't in the bake
- [ ] Lights placed in a level's file, for the bake: ceiling panels, strips, lamps. A material's `glow` only looks bright, it lights nothing
- [ ] Better textures: smoother concrete of more pixels, tiles, painted wall, carpet and wood for an office. A texture's file stops at 128
  pixels a side, that has to go up
- [ ] Normal maps and some shine: a new lit shader, the normals made from a node graph of heights
- [ ] Finishing: small bevels on edges, trims, props, some bloom and colour grading

## Play tests

- [ ] Two people on one screen, and one with the pal, played by hand to the end

## Tools

- [ ] A tool that checks the scene graph created doesn't have overlapping mesh faces
- [x] A tool that checks the puzzle can be solved: `bash bsh/tool.sh level zoles <puzzle> --plays`
