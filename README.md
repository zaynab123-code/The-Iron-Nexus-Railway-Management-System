# FindIt – Campus Lost & Found Management System

CS2003: Data Structures & Business Applications – Capstone Project (C++ console application)

## Project details
FindIt helps students report lost and found items on a university campus. It matches lost and found reports, handles ownership claims in first-in first-out order, lets an administrator verify the real owner, and keeps a record of every recovery.

**Problem:** lost items are reported through WhatsApp groups, social media and reception desks, so reports are scattered, matches are missed, and anyone can claim an item without proof.

**Goals:**
- Keep all lost and found reports in one place.
- Suggest likely matches with a simple, explainable score.
- Verify ownership with private details only the administrator can see.
- Process claims fairly and return each item only once.
- Show how the course data structures and graph algorithms work.

All data structures are written by hand (no STL containers). The program uses only basic C++ headers and `using namespace std;`.

## System architecture
The code is split into four pairs of files in the `src` folder:

| Files | What they contain |
|---|---|
| `Application.h/.cpp` | menus, user input, graph visualisation, `main()` |
| `Services.h/.cpp` | business rules, matching engine, saving and loading files |
| `CampusGraph.h/.cpp` | campus graph, BFS, DFS, Dijkstra |
| `DataStructures.h/.cpp` | linked list, queue, stack, BST, heap, sorting, searching |

How the data structures are used:

| Data structure | Used for |
|---|---|
| Linked list | stores all item records (the one main copy) |
| Binary search tree | finds an item quickly by its ID |
| Max heap | shows the longest-waiting unclaimed items first |
| Queue | pending ownership claims (first in, first out) |
| Stack | undo of the last admin action |
| Graph (adjacency list) | campus locations and walking distances |
| BFS, DFS, Dijkstra | campus routes (fewest walkways, exploration, shortest distance) |
| Linear/binary search, bubble/selection/merge sort, recursion | searching, sorting reports, ranking matches, benchmarking |

Data is saved in four text files in the `data` folder: `items.csv`, `claims.csv`, `private_details.csv`, `history.csv`.

## Features
**Student menu**
1. Report a lost item
2. Report a found item (with private identifying details)
3. Search items / view available found items
4. View potential matches with a score out of 100
5. Submit an ownership claim
6. Check claim status

**Administrator menu (PIN protected)**
7. View all lost items
8. View all found items
9. Review claims
10. Approve or reject claims and confirm handover
11. View unclaimed items
12. Prioritise unclaimed items
13. Find an item by ID (update, edit, delete)
14. Campus routes (BFS, DFS, Dijkstra, comparison, connectivity, ASCII map and step-by-step visualisation)
15. Statistics and algorithm lab (benchmarks and demos)
16. Transaction history
17. Undo last operation

**Matching score (out of 100):** category 25, colour 20, location 20, date 20, name and description 15. A match is only a suggestion; the administrator always verifies ownership using the private details.

## How to run
- **Dev-C++:** open `FindIt.dev` (or add the 8 files from `src` to a new project), set the language standard to ISO C++11, build, then run `run_findit.bat`. Keep the `data` folder next to the program.
- **g++:** `g++ -std=c++11 -O2 -o findit src/*.cpp` then `./findit`
- Administrator PIN: `admin123`

More details are in `HOW_TO_RUN.md`. The `docs` folder has the design notes, test notes and viva guide.

## Testing
`make test` runs 526 checks in 5 test suites. They also passed under AddressSanitizer.

## Group member credits
| Member | Name | Student ID | Contribution |
|---|---|---|---|
| Member 1 | [Name] | [ID] | Item records, linked list, BST, registration and search |
| Member 2 | [Name] | [ID] | Claim queue, undo stack, ownership verification |
| Member 3 | [Name] | [ID] | Matching engine, heap, sorting, searching, benchmarks |
| Member 4 | [Name] | [ID] | Graph, BFS/DFS/Dijkstra, visualisation, file handling, integration |
