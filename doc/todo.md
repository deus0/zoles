# To do

## To verify

Changed on 2026-12-31 and not checked since:

- [ ] No outlines through a portal with Post Processing off, looked at in the game
- [ ] Knocked over, a robot stands up again within seconds, in the game (`capsule_rises` has it in a test)
- [ ] The rest of the play test together: `window`, `tower`, `finish` and the portal home
- [ ] The air is thinner (`zoles_air_friction`): jumps go a little higher and further, nobody hops past a puzzle by it
- [ ] The engine's whole suites and lint, `zoles_boot`, and a release build: only the tests of what was changed ran

## Bugs

- [x] A portal on the ground and one on a wall: going through them can glitch you out of the map. One with their eye past the edge of a floor's
  fell by it, under the floor. `portal_traverse` has it now
- [x] Up against a wall you could see through it
- [ ] The pal can't step through a portal opened 30 cm over the floor, a player can
- [ ] The pal gives up on a long walk after 14 seconds when it's played by orders (`friend_gives_up`)

## Building

- [x] A mesh builder for the grayboxing, like Unity's ProBuilder ([builder](../zox/doc/modules/builder.md)): shapes, extrudes, cuts, materials and
  textures by node graphs, put in a level with a `build` line. `--level gallery` shows the first concrete walls
- [ ] An editor for it: faces, edges and corners picked and pulled by hand. It's all in graph files today
- [ ] Rounded edges (bevels)
- [x] Concrete in the chambers, each a look of its own, and white tiles on what takes portals
- [x] A home to start from and come back to, and four more chambers: `fling`, `store`, `window`, `tower`
- [ ] A black screen as it starts, about 20 seconds in a debug build: every room's light is baked in one frame. A room a frame, or the bake kept in a
  file, and something to look at meanwhile

## Tests

- [ ] A test that each puzzle can be solved: a robot plays every room through by its real moves, shots and jumps, and its door has to open. `fling`
  couldn't be, the air's drag stopped one short of the ledge

## Models

- [ ] Next: a new submodule of the engine, `models/poly`, by how Zeland generates its models, using what it can of the builder (shapes, cuts, normals,
  materials, baked light). The robots, the crates and the portal gun to start with ([plan](../zox/doc/plans/poly_models.md))

## Menu

- [ ] A main menu like the one in `ref/main menu`: the title and a plain list of words down the left, over one of our own rooms, drawn live and warmly lit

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
