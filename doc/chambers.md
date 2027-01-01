# Zoles

Notes
- Puzzles should require both characters
- They should be organized in a way

Chamber 1: The Office
- Start in office
- end you find out you're in a Labratory
- simpler buttons to push
- portal gun find at end
- teach basic wires / buttons / cooperation teaching

Chamber 2: Labratory
- Pickup portal gun here
- These are our panels and concrete walls
- Turrets
- Gravity Fields

Chamber 3: Cake Factory
- Make cakes, testing appliances
- inspired by overcook, less intense, more Puzzles
- instructions on walls
- pushing buttons
- following instructions
- crack eggs
- mixing bowls
- flour in
- open cupboards and get ingredients
- put in oven
- grab out when timer goes off
- coloring into the cake
- portals involved somehow

# As built

It starts in the hub: three arches, one to each chamber. The office's is open, the laboratory's opens once the office is done and the cake factory's once the laboratory is.
Both robots on the plate behind an arch go there, and both on a chamber's last plate come back. A tick over an arch says it's done.

Each puzzle is a file of its own (`src/res/graphs/office_1.graph`), ends on a plate that wants both, and has a play both robots solve it by (`src/res/plays/office_1.play`):
`bash bsh/tool.sh level zoles office_1` in `zox/` to play it, `--plays` after it to watch it solved ([tools](../zox/doc/engine/tools.md)).

## The office

No guns yet. Buttons, plates, wires to follow, and each other.

| # | The puzzle |
| :--- | :--- |
| 1 | Buttons: two of them, too far apart for one robot to get to both in time. Pushed together, the door opens for good |
| 2 | Plates: a door is open only while someone stands for it. One holds the way for the other, who holds another on the far side |
| 3 | The mail room: a parcel in a store that's open only while its plate's held, and a plate that only weighs parcels |
| 4 | The control booth: one walks a corridor of doors, the other sees it all through a window and has their buttons. The wires say which is whose, and they cross |
| 5 | The archive lift: it goes only while its plate's pressed. The first one up finds what can press it for both |
| 6 | The post: two rooms and a hatch between them no one fits through. Each has the other's parcel |
| 7 | The way out: all of the office at once. Behind the last door there's no street, but concrete and a pair of portal guns |

## The laboratory

Concrete, white panels that take portals, and things that want them gone. Both have their guns.

| # | The puzzle |
| :--- | :--- |
| 1 | The shutter: a pit too wide to jump, and the panel over it is shut off but for who holds its plate. The one who gets across can open it for good |
| 2 | Islands: a button on each, over a pit. Both pushed at once raise the bridge, so each has to get to one by portals of their own |
| 3 | Two turrets: each has a lane, and a plate that shuts it off. One of them's here, the other's past them |
| 4 | Gravity fields: one carries you over the pit as long as its plate's pressed. The other one always comes back, and carries anything |
| 5 | The cell: its button opens the way on, and it has no way out but a panel that whoever's in it can't pair. The one outside can, through the bars |
| 6 | The shield: a hall with a turret down it, and nothing to hide behind but what can be carried. One holds that, and is too slow to get out from behind it: the one in their shadow slips by, and there's a plate there that puts it to sleep |
| 7 | The tower: up by a field the other holds on, and up there the button that lets them follow. Two more for the last door |

## The cake factory

Food is carried by hand and put on machines, which say on the wall what they take. What's used is back where it was, so nothing runs out.

| # | The puzzle |
| :--- | :--- |
| 1 | The pantry: an egg in one cupboard, flour in the other, and a plate by each that opens the one across the room. Both go in the bowl |
| 2 | The oven: its gas is on only while a plate far from it is held, and what's in it burns soon after it's done |
| 3 | Two kitchens over a drop: the eggs and their cracker on this side, the flour and the bowl on that one. Each machine runs on a plate across from it, and what's made gets over by portal |
| 4 | The order of the day: a cake in a colour that's only on the wall of one room, and the colours are mixed in the other. The mixers run on a plate under the picture |
| 5 | The belt: what's on it floats through a slot in the wall for as long as its plate's held. One sends, the other has to be there for it. A button lets one through to there, and no one can push it and be at the door in time |
| 6 | Two layers: an oven each, lit by two buttons pushed at once, and both done at once. What's left in burns |
| 7 | A birthday: an egg from a ledge that takes a portal, a bowl that takes one to turn it, an oven that burns, a candle, and a party for whoever brings it |

## What play testing changed

- Hands hold things 0.75 m up: counters and machines are 0.7 m high, parcels light and under 0.4 m wide
- A plate for a crate is never on the way to a door: it gets kicked off
- A portal's middle is about a metre up where it's to be walked into
- Nothing needs to be quicker than a walk: a door held by a button gives a second or two more than it takes
