# ZOLES

A first person puzzle game of portals, plates and crates made with [zox](https://github.com/deus0/zox). Two small robots go through three chambers and need each other to: you and a pal, or two of you on one screen. It's a graybox: plain shapes, no art yet.

- A door opens once every robot is on its chamber's green plate
- Portals open on the light panels only. Each robot has a pair of its own, and anyone can go through either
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

## Its chambers

They're text files in `src/res/graphs`, a line for each wall, door or plate ([levels](zox/doc/modules/levels.md)): `chambers.graph` puts `gap`, `weight` and `lift` together. Change a line and start it again.

What's left to do is in [todo.md](todo.md). Its code is in `src/`, the engine in `zox/`. The first run gets what the engine builds with, and takes some minutes.

## License

Free and open source under the GPL, as the engine is ([license](license)).
