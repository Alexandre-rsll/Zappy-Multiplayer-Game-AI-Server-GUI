# Developer Documentation

This document explains how the project is organized and how new components can be integrated while respecting the current architecture.

The project follows a modular design where reusable components are implemented as static libraries under `libs/`. Executables (`server` and `gui`) only assemble these libraries and provide the application entry point.

---

# Repository Structure

```
.
├── ai/
│   └── Python implementation of the AI
│
├── gui/
│   └── GUI executable
│
├── server/
│   └── Server executable
│
├── libs/
│   ├── cli/
│   ├── game/
│   ├── gui_client/
│   ├── gui_protocol/
│   ├── logger/
│   ├── network_server/
│   └── protocol/
```

The `libs` directory contains reusable components shared by the different executables.

---

# Library Overview

## cli

Responsible for parsing command-line arguments.

Instead of implementing argument parsing in every executable, the project centralizes this logic inside the `cli` library.

Typical responsibilities:

- parsing command line options
- validating parameters
- exposing a common interface to retrieve configuration

This allows every executable to use the same parsing logic.

---

## game

The `game` library contains the server-side representation of the game world.

Examples include:

- world representation
- tiles
- resources
- players
- game rules

Networking code should never directly modify these objects.

Instead, protocol handlers manipulate the game state through this library.

---

## gui_client

This library contains the implementation of the graphical client.

Unlike some architectures where networking and rendering are separated, this project groups both responsibilities inside `gui_client`.

It contains components responsible for:

- connecting to the server
- receiving protocol messages
- maintaining the local game state
- rendering the world

The executable located in `gui/` mainly initializes this library.

---

## gui_protocol

This library translates protocol messages received from the server into modifications of the local GUI state.

Its goal is to isolate protocol parsing from rendering.

When a packet is received:

```
Server

↓

Packet

↓

gui_protocol

↓

GameState

↓

Renderer
```

Adding support for a new protocol message should primarily require modifications inside this library.

---

## network_server

This library implements the low-level networking used by the server.

Responsibilities include:

- listening sockets
- accepting clients
- sending packets
- receiving packets
- connection management

It should remain independent from the game logic.

---

## protocol

This library contains the implementation of the Zappy protocol.

It is responsible for:

- parsing commands
- dispatching commands
- validating protocol syntax
- invoking the appropriate game logic

The protocol layer acts as the bridge between networking and the game world.

```
Client

↓

network_server

↓

protocol

↓

game
```

---

## logger

Centralized logging utilities used throughout the project.

Using a shared logger keeps output formatting consistent and avoids duplicating logging code.

---

# AI Architecture

Unlike the C++ components, the AI is implemented in Python.

It is completely independent from the CMake build system and is executed through its own launcher.

The AI is organized as a Python package.

```
ai/
└── zappy_ai/
```

Decision making is split into multiple behaviours located under the `decision/roles` package.

Examples include:

- leader
- collector
- forker
- survivor

Each role encapsulates a specific behaviour while sharing the same networking layer.

This design allows new behaviours to be introduced without modifying the communication code.

To add a new AI role:

1. Create a new module inside `decision/roles`.
2. Implement the decision logic.
3. Register the role in the dispatcher.
4. Reuse the existing networking layer.

No protocol changes should be required.

---

# Extending the GUI

The recommended extension point is **not** the networking layer.

Instead:

- reuse `gui_client`
- extend rendering components
- add support for additional protocol messages inside `gui_protocol`

If a new visualization feature requires additional game information, the protocol should be extended before modifying the renderer.

---

# Extending the Server

Most gameplay features should be implemented by modifying:

- `game` for new game mechanics
- `protocol` for new protocol commands

Networking should only be modified when the communication mechanism itself changes.

Keeping these layers separated makes the project easier to maintain.

---

# Adding a New Library

When introducing a new feature, first determine whether it deserves its own reusable module.

For example:

```
libs/statistics/
```

The new library should expose a small public interface and remain independent from unrelated components.

Once implemented, it can be linked by the executables or other libraries through CMake.

---

# Design Principles

The project follows several architectural principles.

## Separation of Responsibilities

Each library focuses on one aspect of the application.

Examples:

- protocol handling
- networking
- game logic
- logging
- GUI

---

## Reusability

Libraries are designed to be reused by multiple executables whenever possible.

---

## Modularity

New features should be implemented by extending existing libraries or adding new ones instead of modifying unrelated code.

---

## Maintainability

Communication, protocol handling and game logic remain separated to reduce coupling and simplify debugging.