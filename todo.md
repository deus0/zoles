# To do

## Bugs

- [ ] A portal on the ground and one on a wall: going through them can glitch you out of the map (found playing by hand, 2026-12-31).
  Not looked into yet. Likely in the end room, the only one whose floor takes portals (`room end`, `portals=all`, in
  `src/res/graphs/chambers.graph`)

## Building

- [ ] A mesh builder for the grayboxing, like Unity's ProBuilder: rooms and shapes put together and changed in the editor, not in
  text lines alone
  - simple textures on faces, a grid one first, so sizes can be read
  - mesh tweaks: faces, edges and corners pushed and pulled, faces cut, edges rounded
  - other small refinements as the rooms need them
  - what it makes stays in the level's node graphs ([levels](zox/doc/modules/levels.md)), solid and good for portals as the boxes are

## Play tests

- [ ] Two people on one screen, and one with the pal, played by hand to the end
