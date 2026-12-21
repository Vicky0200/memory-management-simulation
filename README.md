# Memory Management Simulation

![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)
![STL](https://img.shields.io/badge/Library-C%2B%2B%20STL-00599C.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)

A C++17 simulation of dynamic contiguous memory management supporting **First-Fit allocation**, **in-place contiguous extension**, **right-trimmed deallocation with bidirectional coalescing**, **terminated-ID tracking**, **memory compaction**, and **fragmentation reporting**.

This repository documents the evolution from an initial cell-by-cell array implementation (`v1_initial.cpp`, written under timed constraints) to an interval-based C++ STL architecture (`main.cpp`) that decouples time and space complexity from total memory size `N`.

---

## Optimization Journey: `v1` vs `v2`

Let **`N`** = total memory units, **`P`** = active processes, **`F`** = disjoint free blocks, and **`D`** = terminated process IDs.

| Aspect | `v1` — Initial Approach (`src/v1_initial.cpp`) | `v2` — Interval STL Approach (`src/main.cpp`) |
| :--- | :--- | :--- |
| **Memory Representation** | Cell-by-cell simulation via `std::vector<int> mem(N, 0)` | Inclusive `[start, end]` intervals via `std::set` & `std::unordered_map` |
| **Terminated ID Tracking** | Fixed-size `std::vector<int> dead(205, 0)` (capped ID range) | `std::unordered_set<long long> dead` (arbitrary 64-bit IDs) |
| **Space Complexity** | `O(N)` — bound to total memory size | `O(P + F + D)` — independent of `N` (scales to `long long` ranges) |
| **`ALLOCATE` (Extend ID)** | `O(N)` — `std::find` + linear scan for last occurrence | `O(log F)` — average `O(1)` lookup + `lower_bound({end + 1, -1})` |
| **`ALLOCATE` (New ID — First-Fit)** | `O(N)` — scans individual cells for `size` consecutive zeros | `O(F)` — scans disjoint free intervals + `O(log F)` set update |
| **`FREE` (with Coalescing)** | `O(N)` — `std::find` + full scan to count & clear rightmost cells | `O(log F)` — `lower_bound` + `prev(it)` left/right neighbor merge |
| **`COMPACT`** | `O(N)` — in-place two-pointer zero compaction (`O(1)` extra space) | `O(P log P + F)` — sorts active intervals by `start` and repacks from `0` |
| **`REPORT`** | `O(N)` — two linear passes over `mem` | `O(F)` — single pass over `freeBlocks` |

---

## Architecture (`src/main.cpp`)

| Data Structure | Type | Role |
| :--- | :--- | :--- |
| `active` | `std::unordered_map<ll, std::pair<ll, ll>>` | Maps each active process ID to its inclusive `[start, end]` range |
| `freeBlocks` | `std::set<std::pair<ll, ll>>` | Maintains disjoint free intervals `[start, end]` sorted by `start` address |
| `dead` | `std::unordered_set<ll>` | Stores terminated process IDs so fully freed IDs cannot be re-allocated |

> **Design Trade-off:** `freeBlocks` is ordered by `start` address rather than block size so that `FREE` coalescing and contiguous `ALLOCATE` extensions run in `O(log F)`. Consequently, First-Fit allocation scans `freeBlocks` in `O(F)` instead of scanning `N` individual memory units.

---

## Supported Commands

**Input Format:** First line takes `N Q` (0-indexed memory `[0, N - 1]` and `Q` operations), followed by `Q` commands:

* **`ALLOCATE id size`** — Ignores terminated (`dead`) IDs and non-positive sizes.
  * *Existing active ID:* Extends the process in place if an adjacent free block starting at `end + 1` has length `>= size`.
  * *New ID:* Uses **First-Fit** to allocate the earliest free block with length `>= size`.
* **`FREE id size`** — Frees the rightmost `size` units of an active process (if occupied length `>= size`).
  * Marks `id` as `dead` if all of its units are freed.
  * Automatically merges (coalesces) the freed interval with adjacent left and right free blocks.
* **`COMPACT`** — Relocates all active processes contiguously starting from address `0` (preserving relative order) and consolidates remaining free memory into `[curr, N - 1]`.
* **`REPORT`** — Outputs `totalFree maxBlock groups` (total free units, largest contiguous free block, and number of disjoint free intervals).

### Sample Run

**Input:**
```text
10 7
ALLOCATE 1 4
ALLOCATE 2 3
FREE 1 2
REPORT
ALLOCATE 1 1
COMPACT
REPORT
```

**Output:**
```text
5 3 2
4 4 1
```

**Trace:**
1. After `ALLOCATE 1 4` and `ALLOCATE 2 3`: Process `1` = `[0, 3]`, Process `2` = `[4, 6]`, Free = `[7, 9]`.
2. After `FREE 1 2`: Process `1` shrinks to `[0, 1]`; Free = `[2, 3]`, `[7, 9]` → `REPORT` prints `5 3 2`.
3. `ALLOCATE 1 1` extends Process `1` to `[0, 2]`; `COMPACT` packs `1` (`[0, 2]`) and `2` (`[3, 5]`), leaving `[6, 9]` → `REPORT` prints `4 4 1`.

---

## Project Structure

```text
memory-management-simulation/
├── src/
│   ├── main.cpp            # Interval-based STL implementation (v2)
│   └── v1_initial.cpp      # Initial cell-level vector implementation (v1)
├── .gitignore              # Ignores compiled binaries and local build artifacts
├── LICENSE                 # MIT License
└── README.md               # Project documentation
```

---

## Getting Started

### Prerequisites
* A C++ compiler supporting **C++17** or later (`g++`, `clang++`, or MSVC).

### Clone, Compile & Run
```bash
git clone [https://github.com/Vicky0200/memory-management-simulation.git](https://github.com/Vicky0200/memory-management-simulation.git)
cd memory-management-simulation

# Compile & run v2 (Interval-based STL)
g++ -std=c++17 -O2 src/main.cpp -o mem_sim
./mem_sim

# Compile & run v1 (Cell-level vector)
g++ -std=c++17 src/v1_initial.cpp -o mem_sim_v1
./mem_sim_v1
```

---

## Tech Stack
* **Language:** C++17
* **Standard Library:** C++ STL (`std::set`, `std::unordered_map`, `std::unordered_set`, `std::vector`, `std::algorithm`)

---

## Author
**Vicky Kumar**  
* GitHub: [@Vicky0200](https://github.com/Vicky0200)

---

## License
This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.
