# ZOLES

A first person puzzle game of portals, plates and crates made with [zox](https://github.com/deus0/zox). Two small robots leave home, go through seven chambers and need each other to: you and a pal, or two of you on one screen. The arch at home opens once they've all been done, and leads back from the end. Its rooms are bare concrete, made by node graphs.

- A door opens once every robot is on its chamber's green plate
- Portals open on the white tiles only. Each robot has a pair of its own, and anyone can go through either
- The red plate needs a crate, the orange one anybody

| Key | Gamepad | Does |
| :--- | :--- | :--- |
| W, A, S, D | left stick | walk |
| Mouse | right stick | look around |
| Space | A | jump |
| Left mouse button | right trigger | shoot the blue portal |
| Right mouse button | left trigger | shoot the red portal |
| E | B | pick a crate up, put it down |

| Command | Does |
| :--- | :--- |
| `make run` | builds it and starts it |
| `make dev` | builds it for debugging |
| `make test` | runs its tests |
| `make package` | makes a zip in `zox/zip/` |

| Started with | Does |
| :--- | :--- |
| | you and a pal that helps |
| `--splitscreen` | two of you: one on the keyboard, one on a gamepad |
| `--alone` | one robot, no pal |
| `--level gallery` | a room of concrete walls to look at |
| `--friend <file>` | the pal goes by orders written to the file, for a program to play it (`src/sys/friend.c`) |

## Its chambers

They're text files in `src/res/graphs`, a line for each wall, door or plate ([levels](zox/doc/modules/levels.md)): `chambers.graph` puts `home`, `gap`, `weight`, `lift`, `fling`, `store`, `window`, `tower` and `finish` together. What each looks like is a file beside it: `gap_look` its concrete and `gap_panels` its white tiles, both made by [the builder](zox/doc/modules/builder.md). Change a line and start it again. The gallery's walls are there too (`concrete_wall`, `concrete_door`, `concrete_window`, `concrete_arch`).

What's left to do is in [doc/todo.md](doc/todo.md). Its code is in `src/`, the engine in `zox/`. The first run gets what the engine builds with, and takes some minutes.

## License

Free and open source under the GPL, as the engine is ([license](license)).
