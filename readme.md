# ZOLES

A first person puzzle game of portals, plates and crates made with [zox](https://github.com/deus0/zox). Two robots start in a hub and go through three chambers of seven puzzles, an office, a laboratory and a cake factory, and need each other for each: you and a pal, or two of you on one screen. A chamber done opens the next one's arch in the hub. Its rooms are made by node graphs.

- A puzzle is done once both robots are on its last plate
- Wires lead from a button or a plate to what it works, and light up with it
- The guns are at the end of the office. Portals open on white panels only. Each robot has a pair of its own, and anyone can go through either
- The pal waits to be told: look at a place, a button or a thing and ping it, and it goes there, pushes it or fetches it
- What's done is saved as you go

| Key | Gamepad | Does |
| :--- | :--- | :--- |
| W, A, S, D | left stick | walk |
| Mouse | right stick | look around |
| Space | A | jump |
| Left mouse button | right trigger | shoot the blue portal |
| Right mouse button | left trigger | shoot the red portal |
| E | B | push a button, pick a thing up, put it down |
| Q | left bumper | ping: the pal goes to what you look at |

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
| `--level office_3` | right into one puzzle, or a whole chamber (`lab`) |
| `--level lab_2 --plays` | both robots play it by themselves |
| `--friend <file>` | the pal goes by orders written to the file, for a program to play it (`src/sys/friend.c`) |

## Its chambers

They're text files in `src/res/graphs`, a line for each wall, door or plate ([levels](zox/doc/modules/levels.md)): `hub`, and `office`, `lab` and `cake`, which put `office_1` to `cake_7` together. Each puzzle is told in [doc/chambers.md](doc/chambers.md). Their walls and things are files beside them, made by [the builder](zox/doc/modules/builder.md). Change a line and start it again. The gallery's walls are there too (`concrete_wall`, `concrete_door`, `concrete_window`, `concrete_arch`).

What's left to do is in [doc/todo.md](doc/todo.md). Its code is in `src/`, the engine in `zox/`. The first run gets what the engine builds with, and takes some minutes.

## License

Free and open source under the GPL, as the engine is ([license](license)).
