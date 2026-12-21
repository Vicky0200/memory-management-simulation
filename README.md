# Memory Management Simulation

![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)
![STL](https://img.shields.io/badge/Library-C%2B%2B%20STL-00599C.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)

A C++ memory management simulation demonstrating dynamic memory allocation, deallocation, and contiguous block merging (coalescing). This project documents the evolution from an initial timed competitive programming implementation (`v1`) to an optimized, scalable C++ STL solution (`v2`) using `std::set` and `std::map`.

---

## Key Features

* **Dynamic Allocation:** Efficiently searches and allocates available memory blocks based on requested size.
* **Deallocation:** Safely frees allocated blocks and restores them to the available memory pool.
* **Block Merging (Coalescing):** Automatically merges adjacent free blocks upon deallocation to minimize external fragmentation.
* **Dual Implementation:** Includes both the initial timed-constraint approach and the refactored STL-optimized version for direct comparison.

---

## Optimization Journey (v1 vs v2)

| Aspect | v1 — Initial Approach (`v1_initial.cpp`) | v2 — Optimized Approach (`main.cpp`) |
| :--- | :--- | :--- |
| **Context** | Built under timed constraints | Refactored for scalability and clean architecture |
| **Core Data Structures** | Basic linear structures / manual tracking | `std::map` & `std::set` (Balanced BSTs) |
| **Lookup & Allocation** | Linear scan — `O(N)` | Logarithmic lookup — `O(log N)` |
| **Deallocation & Merging** | Linear traversal — `O(N)` | Direct neighbor check via iterators — `O(log N)` |
| **Scalability** | Suitable for small inputs | Handles large-scale allocation/deallocation streams efficiently |

---

## Project Structure

```text
memory-management-simulation/
├── src/
│   ├── main.cpp            # Optimized STL implementation (std::set & std::map)
│   └── v1_initial.cpp      # Initial timed implementation
├── .gitignore              # Ignores compiled binaries and local build artifacts
├── LICENSE                 # MIT License
└── README.md               # Project documentation
```

---

## Getting Started

### Prerequisites
* A C++ compiler supporting **C++17** or later (`g++`, `clang++`, or MSVC).

### Clone the Repository
```bash
git clone [https://github.com/Vicky0200/memory-management-simulation.git](https://github.com/Vicky0200/memory-management-simulation.git)
cd memory-management-simulation
```

### Compile & Run

**Optimized Version (`v2`):**
```bash
g++ -std=c++17 -O2 src/main.cpp -o mem_sim
./mem_sim
```

**Initial Version (`v1`):**
```bash
g++ -std=c++17 src/v1_initial.cpp -o mem_sim_v1
./mem_sim_v1
```

---

## Tech Stack
* **Language:** C++ (C++17)
* **Standard Library:** C++ STL (`std::set`, `std::map`)

---

## Author
**Vicky Kumar**  
* GitHub: [@Vicky0200](https://github.com/Vicky0200)

---

## License
This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.
