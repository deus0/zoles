# To do

## To verify

Changed on 2026-12-31 and not checked since:

- [ ] No outlines through a portal with Post Processing off, looked at in the game
- [ ] Knocked over, a robot stands up again within seconds, in the game (`capsule_rises` has it in a test)
- [ ] The rest of the play test together: `window`, `tower`, `hub` and the portal back to the office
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
- [x] Four more chambers: `fling`, `store`, `window`, `tower`
- [x] An office to wake up in, with a wooden door onto the first passage (`office`), and the main hub after the first seven chambers (`hub`), its portal
  back to the office
- [ ] The hub: chambers done shown in it, a shop or a vending machine, and the way on to the next chambers
- [ ] A black screen as it starts, about 20 seconds in a debug build: every room's light is baked in one frame. A room a frame, or the bake kept in a
  file, and something to look at meanwhile

## Tests

- [ ] A test that each puzzle can be solved: a robot plays every room through by its real moves, shots and jumps, and its door has to open. `fling`
  couldn't be, the air's drag stopped one short of the ledge

## Models

- [ ] Wire up the switches along ground/walls to the doors
- [ ] Make the cube a little bigger like portals/companion cube (just a good size, atm feels a bit tiny)
- [ ] bridge in puzzle 3 should be better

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
- [ ] A tool that checks the puzzle can be solved
