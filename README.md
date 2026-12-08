# 🚆 The Iron Nexus

**Real-Time Railway Management System** — a console application written in C++ with every data structure built from scratch. No STL containers, all memory managed manually.

> Data Structures & Algorithms Project

**Authors:** Aimon Alamgir (24i-065) · Rida Zainab (24i-0521)

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Architecture](#architecture)
- [Getting Started](#getting-started)
- [Usage Guide](#usage-guide)
- [Screenshots](#screenshots)
- [File Persistence](#file-persistence)
- [Complexity Summary](#complexity-summary)
- [Error Handling](#error-handling)
- [Design Decisions](#design-decisions)
- [Project Structure](#project-structure)

---

## Overview

The Iron Nexus models a Railway Authority's day-to-day operations: a fleet of trains, dynamic coach configurations, a network of stations, seat bookings, and an audit trail of everything an operator does.

We treated each problem domain independently and picked the data structure that best fits its worst-case requirement. The result is **five modules, five data structures**, wired together behind a single menu-driven interface.

## Features

- **Train registry** with guaranteed O(log n) insert, search and delete
- **Coach management** with insert and remove at any position, plus bidirectional display and reversal for return journeys
- **Railway network** with shortest-path routing between up to 15 stations
- **Seat booking** with instant lookups and sorted display for staff
- **Operation log** with reverse-chronological history
- **Undo / Redo** (bonus)
- **Colored terminal output** (bonus)
- **Hierarchical tree-form saves** for the AVL tree and seat BSTs (bonus)
- **Input validation** across every menu

## Architecture

| Module | Data Structure | Responsibility |
| --- | --- | --- |
| 1 · Train Registry | **AVL Tree** | Fast insert, search and delete by Train ID |
| 2 · Coach Management | **Doubly Linked List** | Insert/remove anywhere, forward and reverse traversal, reversal |
| 3 · Railway Network | **Adjacency List + Dijkstra** | Shortest path across up to 15 stations, dynamic updates |
| 4 · Seat Chart | **Hash Table + BST** (dual layer) | O(1) booking lookups, sorted display for staff |
| 5 · Operation Log | **Stack (LIFO)** | Audit trail, undo/redo support |

## Getting Started

### Requirements

- A C++ compiler with C++11 or later support (g++, MSVC, or clang)
- **Windows terminal** recommended, since the colored output enables virtual terminal processing through `SetConsoleMode`

### Build

```bash
g++ -std=c++11 "main(dsa).cpp" -o iron_nexus.exe
```

Run the build command from the project folder using PowerShell with g++ installed.

### Run

```bash
.\iron_nexus.exe
```

## Usage Guide

On launch you'll see the main menu:

```
+==================================+
|   THE IRON NEXUS -- MAIN MENU    |
+==================================+
  [TRAINS]
   1. Register New Train
   2. Decommission Train
   3. Search Train (by ID or Name)
   4. View Train Registry
  [COACHES]
   5. Manage Coaches
  [NETWORK]
   6. Manage Railway Network
  [SEATS]
   7. Manage Seats
  [SYSTEM]
   8. Operation Log / Undo / Redo
   9. Save System
  10. Load System
   0. Exit
```

### Trains (1–4)

| Option | What it does |
| --- | --- |
| Register New Train | Enter a Train ID, name, route and total seats. Duplicate IDs are rejected. |
| Decommission Train | Removes a train from the registry after a confirmation prompt. |
| Search Train | Look up a train by ID or by name. |
| View Train Registry | Lists all trains using **In-Order** (sorted by ID), **Pre-Order** or **Post-Order** traversal. |

### Coaches (5)

Choose a Train ID, then pick an operation:

| # | Operation | # | Operation |
| --- | --- | --- | --- |
| 1 | Add Front | 6 | Reverse |
| 2 | Add Back | 7 | Display Forward |
| 3 | Insert After | 8 | Display Reverse |
| 4 | Insert Before | 9 | Find Coach |
| 5 | Remove | | |

Each coach has an ID, a type (`VIP` / `Economy` / `Sleeper`) and a capacity.

### Railway Network (6)

Add or remove stations (maximum 15), add tracks with distances in km, and find the shortest path between two stations.

### Seats (7)

Choose a Train ID, then pick an operation:

| # | Operation |
| --- | --- |
| 1 | Book Seat |
| 2 | Cancel Seat |
| 3 | Check Seat |
| 4 | All Seats |
| 5 | Available Only |
| 6 | Booked Only |

### System (8–10)

- **Operation Log / Undo / Redo** shows recent actions, newest first, and lets you step backward and forward through them.
- **Save System** offers: `1` Save All · `2` Trains Only · `3` Network Only · `4` Log Only · `5` AVL Tree Form · `6` Seat BST Forms
- **Load System** restores a previous session from disk.

## Screenshots

A walkthrough of the system in the order you would normally use it.

### 1. Main menu
The entry point, with all modules grouped by category.

![Main menu](screenshots/01_main_menu.png)

### 2. Registering a train and viewing the registry
A new train is registered, then the registry is displayed using in-order traversal (sorted by Train ID).

![Register train and view registry](screenshots/02_register_and_view_trains.png)

### 3. Adding coaches
Coaches are added to the front and back of a train's doubly linked list.

![Add coaches](screenshots/03_add_coaches.png)

### 4. Booking and cancelling seats
Seat operations use the hash table for instant lookups, and every action is recorded in the operation log.

![Seat booking and cancellation](screenshots/04_seat_booking_and_cancel.png)

### 5. Reversing coaches and decommissioning a train
Coach order is reversed for the return journey, and a train is removed from the registry after a confirmation prompt.

![Reverse coaches and decommission train](screenshots/05_reverse_and_decommission.png)

### 6. Coach configuration and saving the system
The coach chain is displayed in both directions, then the full system is written to disk, including the AVL and seat BST tree-form files.

![Coach display and save system](screenshots/06_coach_display_and_save.png)

## File Persistence

A full save (option 9 → 1) writes five files:

| File | Contents |
| --- | --- |
| `trains.dat` | Trains, their coaches (saved front to back) and seat bookings |
| `trains_tree.txt` | AVL tree in indented pre-order form, with depth shown by indentation and node height annotated |
| `seats_tree.txt` | Each train's seat BST in indented pre-order form, with booking status and passenger name |
| `network.dat` | Stations and track edges |
| `log.dat` | Operation log, oldest first, so it reads as a proper audit trail |

On load, coaches are rebuilt with `addBack` to preserve the original order. The seat structure is regenerated from each train's seat count, then bookings are restored on top.

## Complexity Summary

| Module | Operation | Time | Space |
| --- | --- | --- | --- |
| Train Registry (AVL) | Insert / Search / Delete | O(log n) | O(n) |
| Train Registry (AVL) | Any traversal | O(n) | O(h) |
| Coach List | Front or back insert | O(1) | O(c) |
| Coach List | Insert after / Remove | O(n) find + O(1) splice | O(1) |
| Coach List | Reverse | O(c) | O(1) |
| Railway Graph | Add station or edge | O(1) | O(V + E) |
| Railway Graph | Dijkstra shortest path | O(V²) | O(V) |
| Seat Hash Table | Book / Cancel / Check | O(1) average | O(2s) |
| Seat BST | Ordered display | O(s) | O(h) |
| Operation Log (Stack) | Push / Peek / Pop | O(1) | O(ops) |
| Undo / Redo | Undo or Redo | O(1) | O(ops) |

*n = trains · c = coaches on a train · V = stations · E = edges · s = seats · h = tree height · ops = logged operations*

## Error Handling

The system validates input before touching any data structure, to handle invalid input gracefully.

| Scenario | Behavior |
| --- | --- |
| Duplicate Train ID | Rejected; candidate object is freed to avoid a leak |
| Booking a non-existent seat | Error printed, no state change |
| Booking an already-booked seat | Rejected; checked in both hash table and BST |
| Cancelling an unbooked seat | Rejected; no phantom cancellations |
| No path between stations | Clear "No path exists" message |
| More than 15 stations | Blocked by `MAX_STATIONS` check |
| Self-loop edge | Rejected |
| Zero or negative distance | Rejected |
| Duplicate coach ID on a train | Rejected before insert |
| Non-numeric menu input | `safeInt()` re-prompts and clears the `cin` error state |
| File open failure | Error printed, operation aborted cleanly |

## Design Decisions

**AVL over Red-Black tree.** Lookups far outnumber insertions in a train registry. AVL's stricter balance (height ≤ 1.44 log n) means faster searches, and the extra rotations on insert are a negligible cost.

**Open addressing over chaining (seat hash table).** Entries live in one contiguous array, which is more cache-friendly. Capacity is set to twice the seat count, keeping the load factor under 0.5 and probe chains short.

**Simple O(V²) Dijkstra over a heap version.** With at most 15 stations, the difference is roughly 225 versus 60 operations, which is imperceptible. The simpler version avoided writing a custom priority queue and left more effort for edge cases.

**Two structures for seats.** Passengers need instant status lookups (hash table) while staff need sorted listings (BST). Both are updated together on every book and cancel, so they stay in sync.

**Linked-list stack for the log.** The number of operations in a long session is unbounded, so a linked stack never needs resizing.

## Project Structure

```
dsa_proj/
├── main(dsa).cpp         # source code and menu
├── .gitignore            # excludes build outputs and generated save files
├── screenshots/          # images used in this README
│   ├── 01_main_menu.png
│   ├── 02_register_and_view_trains.png
│   ├── 03_add_coaches.png
│   ├── 04_seat_booking_and_cancel.png
│   ├── 05_reverse_and_decommission.png
│   └── 06_coach_display_and_save.png
├── trains.dat            # generated on save
├── trains_tree.txt       # generated on save
├── seats_tree.txt        # generated on save
├── network.dat           # generated on save
├── log.dat               # generated on save
└── README.md
```

> Save files are generated at runtime and are excluded from Git by `.gitignore`.

---

*Built from scratch, with no STL containers, to understand when each data structure genuinely earns its place.*