# Zappy

A networked multiplayer game in which teams of autonomous AI clients compete on a toroidal map to be the first to raise six players to the maximum level. The project has three programs: a C++20 game server, a 3D C++ viewer built on raylib, and a Python AI client.

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C)
![Python 3](https://img.shields.io/badge/Python-3-3776AB)
![CMake](https://img.shields.io/badge/build-CMake-064F8C)
![raylib 5.5](https://img.shields.io/badge/raylib-5.5-black)

<!-- TODO: add a screenshot or GIF of the 3D viewer (for example docs/gui.png) -->

## The problem

Zappy is a real-time simulation where many independent programs share one world through a text protocol over TCP. The server must handle dozens of clients in a single thread, schedule every action according to a time unit, and keep each player's food clock running. Each AI process only sees a small cone in front of it and can only talk to teammates through a broadcast that gives the direction of the sound, not its source. To win, a team has to collect stones, survive, reproduce and gather the right number of players of the same level on the same tile at the same moment, with no shared memory.

## Features

- **Single-threaded server**: one `poll()` loop handles connections, reads, writes, timed actions and the world clock, with a poll timeout computed from the next command due.
- **Timed command scheduling**: each AI command has a duration in time units, divided by the `-f` frequency, and up to 10 commands are queued per client.
- **Full game rules**: resource spawning, food consumption and death, eggs and `Fork`, `Eject`, sound direction for `Broadcast`, incantation checks (players and stones verified when the ritual starts and again when it ends) and victory detection.
- **Graphical protocol**: the server streams map, player, egg and incantation events to any client that logs in as `GRAPHIC`, and answers its queries (`sgt`, `sst`, `bct`, `ppo`, `plv`, `pin`).
- **3D viewer**: orbit camera, animated per-level player models, resource models, custom lighting shaders, a skybox, music, a log panel, a statistics menu and player or tile selection.
- **Torus view**: press `T` to morph the flat map into a donut, which shows that the world wraps on both axes.
- **Behaviour-tree AI**: each bot switches between four roles (survivor, forker, leader, collector) and runs the matching behaviour tree.
- **Team coordination without shared state**: leaders broadcast encoded recruit calls (`INCANT:<level>:<count>:<rally>`) and collectors walk toward the sound direction.
- **Reinforcement learning bonus**: a tabular Q-learning policy that picks the role instead of the hand-written rules, with training and evaluation scripts.

## Architecture

```mermaid
flowchart LR
    AI1[zappy_ai bots] -- "AI commands (TCP)" --> NS
    GUI[zappy_gui] -- "GRAPHIC + queries (TCP)" --> NS
    subgraph zappy_server
        NS[network_server: poll loop, clients, buffers] --> P[protocol: parsing, durations]
        P --> G[game: World, Trantorian, Resources]
        G --> NS
    end
    NS -- "responses, message K, dead" --> AI1
    NS -- "msz, bct, pnw, pic, seg..." --> GUI
```

The C++ code is split into static libraries under `libs/`. The two executables only assemble them.

- `cli`: shared command-line parser used by the server and the viewer.
- `network_server`: sockets, `poll()` loop, client buffers, command queue, GUI event fan-out.
- `protocol`: command parsing, durations and response formatting.
- `game`: world, tiles, resources, players, eggs, elevation and victory rules.
- `gui_protocol`: turns graphical protocol lines into a local `GameState`.
- `gui_client`: network thread, state snapshot and the raylib `WorldRenderer`.
- `logger`: colored, leveled logging.

The AI (`ai/src/zappy_ai/`) is a separate Python package: `network/` (non-blocking socket, pipelined command queue), `protocol/` (response parsing), `world/` (vision, inventory, mental map), `decision/` (behaviour trees and roles) and `coordination/` (broadcast codec, team knowledge).

**Technical choices**

- **One thread and `poll()` on the server.** All game state lives in one thread, so there are no locks. The loop sleeps until the next socket event, the next command completion or the next resource spawn, whichever comes first.
- **Networking separated from game logic.** Protocol handlers change the world only through the `game` library, so rules can be tested and changed without touching socket code.
- **Two threads in the viewer.** A protocol thread reads the socket and updates `GameState` under a mutex. The render loop draws from a copied snapshot, so a slow frame never blocks the network.
- **raylib through CMake `FetchContent`.** raylib 5.5 and raylib-cpp 5.5.0 are downloaded at configure time, so there is no system package to install.
- **Behaviour trees for the AI.** Roles are composed from small `sequence` and `selector` nodes. A role is chosen on every decision tick from food level, free team slots and known recruit calls, so a bot can stop collecting and go eat as soon as it gets hungry.
- **Pipelined commands.** The AI keeps several commands in flight and matches each response to its command, while unsolicited lines (`message`, `dead`, passive incantations) are handled separately.

## Tech stack

| Component | Technology | Role |
|---|---|---|
| Server | C++20, POSIX sockets, `poll()` | Game engine and TCP server |
| Viewer | C++20, raylib 5.5, raylib-cpp 5.5.0, GLSL shaders | 3D real-time visualisation |
| AI client | Python 3 (standard library only: `selectors`, `socket`, `argparse`) | Autonomous players |
| Bonus AI | Python, tabular Q-learning | Learned role selection |
| Build | CMake 3.20+, `compile.sh` | Builds `zappy_server` and `zappy_gui` |
| Quality | clang-format, clang-tidy, GitHub Actions | Format check, build and lint on every push |

## Installation

Requirements: Linux, CMake 3.20 or newer, `g++` with C++20 support, `make`, `git` and network access (raylib is fetched at configure time), Python 3.9 or newer for the AI. The viewer also needs the OpenGL and X11 development headers. On Debian or Ubuntu (same list as the CI):

```bash
sudo apt install cmake make g++ libgl1-mesa-dev libx11-dev libxrandr-dev \
  libxi-dev libxinerama-dev libxcursor-dev libxkbcommon-dev libwayland-dev
```

Then:

```bash
git clone <repo-url> zappy && cd zappy
./compile.sh re     # configures in build/ and builds zappy_server and zappy_gui at the repository root
```

`compile.sh` options: `re` (clean release build), `d` (clean debug build, verbose), `clean` (remove build artifacts). Without an argument it only runs `cmake --build ./build/`, or configures `build/` if it does not exist yet. The equivalent plain CMake commands are `cmake -B build -DCMAKE_BUILD_TYPE=Release` then `cmake --build build`.

The AI needs no installation: `zappy_ai` is an executable Python launcher at the repository root.

## Usage

### Quick start

Run each program in its own terminal:

```bash
./zappy_server -p 4242 -x 20 -y 20 -n team1 team2 -c 6 -f 100
./zappy_gui -p 4242 -h localhost
./zappy_ai -p 4242 -n team1 -h localhost
```

Start several `zappy_ai` processes per team to fill the slots. Each bot forks new players by itself when its team needs them.

### Commands

| Command | Description |
|---|---|
| `./zappy_server -p PORT -x W -y H -n NAME1 NAME2 ... -c N -f FREQ` | Start the server. Every option has a default (see Configuration) |
| `./zappy_gui -p PORT -h MACHINE` | Open the 3D viewer. Both options are required |
| `./zappy_gui --help` | Print the viewer options |
| `./zappy_ai -p PORT -n TEAM [-h MACHINE] [--debug]` | Start one bot. `-h` defaults to `localhost`, `--debug` logs every exchange on stderr |
| `./zappy_ai --rl -p PORT -n TEAM` | Start one bot that uses the learned role policy from `bonus/` |
| `python3 bonus/training/train_rl.py [--episodes 150] [--bots 6] [--ticks 4000]` | Train the Q-learning policy against the reference server in `ai/binary/` |
| `python3 bonus/training/eval_rl.py [--runs 5] [--bots 6] [--ticks 6000]` | Compare the rule-based and learned policies (max level, incantations, survivors) |

The AI exits with code 0 if its player is still alive when the connection closes, and 1 otherwise. The server and viewer exit with code 84 on error.

### Viewer controls

| Input | Action |
|---|---|
| Right mouse drag, arrow keys | Orbit the camera |
| Mouse wheel | Zoom |
| Left click | Select a player or a tile |
| `T` | Switch between flat map and torus view |

## Configuration

Server options, from `server/src/ZappyServerCore.cpp` and `libs/network_server/include/network_server/Server.hpp`:

| Option | Default | Description |
|---|---|---|
| `-p` | `8080` | TCP port |
| `-x`, `-y` | `30`, `10` | Map width and height |
| `-n` | `PULSE POC` | Team names, space separated |
| `-c` | `3` | Initial slots per team |
| `-f` | `100` | Time units per second (higher is faster) |

The AI role thresholds (food level for survival mode, fork limits, leader patience, recruit call lifetime) are dataclasses in `ai/src/zappy_ai/config/roles_config.py`.

## Project structure

```
server/              # zappy_server entry point and option parsing
gui/                 # zappy_gui entry point, assets (models, textures, shaders, music)
libs/
├── cli/             # shared command-line parser
├── network_server/  # poll loop, clients, command scheduling
├── protocol/        # command parsing and durations
├── game/            # world, players, resources, rules
├── gui_protocol/    # graphical protocol to GameState
├── gui_client/      # network thread and raylib renderer
└── logger/          # logging
ai/src/zappy_ai/     # Python AI: network, protocol, world, decision, coordination
ai/binary/           # reference server and viewer binaries used for AI training
bonus/               # Q-learning AI variant, training and evaluation scripts
zappy_ai             # AI launcher (add --rl for the bonus policy)
compile.sh           # build script used by the CI
```

## Known limitations

- The server and viewer only build on Linux or macOS: the network code uses POSIX `poll()` and sockets.
- There is no automated test suite. The CI checks formatting, builds the project and runs clang-tidy.
- `./zappy_server --help` prints the usage and then exits with code 84, because it is handled as an invalid configuration.
- The Q-learning bonus uses a small hand-made state (food bucket, level, free slots, stones ready, recruit call known). No evaluation results are stored in the repository. <!-- TODO: add eval_rl.py output if available -->

## Documentation

The [developer guide](docs/original-README.md) describes each library, the data flow between them, and how to add a protocol command, an AI role or a new library.

## My role

Built in 6 weeks at Epitech (module G-YEP-400), graded A. I worked across the entire codebase and master every technical part of the project:

- **Network programming**: TCP server in C++20 with POSIX sockets, a single `poll()` loop, per-client read and write buffers, and a client in Python with `selectors`.
- **Real-time scheduling**: timed command queues, poll timeouts from the next due action, food and resource clocks driven by the frequency.
- **Game engine**: world model, resources, eggs, ejection, sound direction on a torus, elevation rules and victory.
- **Protocol design**: the AI and graphical text protocols, parsing and event fan-out to viewers.
- **3D rendering**: raylib and raylib-cpp viewer, orbit camera, GLSL lighting, animated models, flat-to-torus morph, UI panels, and a two-thread design with state snapshots.
- **AI**: behaviour trees, dynamic role selection, mental map, pipelined commands and team coordination through encoded broadcasts.
- **Reinforcement learning**: tabular Q-learning for role selection, automated training and evaluation against a reference server.
- **Software engineering**: modular CMake build with static libraries, `FetchContent`, clang-format, clang-tidy and GitHub Actions CI.

### Team

Team of 4 at Epitech.
