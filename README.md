# data_structures

Implementation of the fundamental data structures in C

---
## Fundamental Data Structures

### 🧱 1. Linear Data Structures

#### 1.1 Static Array
**Concept:** A fixed-size contiguous block of memory that stores elements of the same type.
**Operations:** Access by index (O(1)), insert/delete (O(n)).
**C Implementation:** Just a plain array (`int arr[100];`).

#### 1.2 Dynamic Array (Resizable Array)
**Concept:** An array that grows or shrinks as needed (like `std::vector` in C++).
**Operations:** Append (amortized O(1)), insert/delete (O(n)), random access (O(1)).
**Implementation idea:**
- Use `malloc()` / `realloc()`.
- Double capacity when full, halve when underused.

#### 1.3 Linked List (Singly, Doubly, Circular)
**Concept:** A series of nodes, each pointing to the next (and possibly the previous) node.
**Operations:** Insert/delete at head/tail (O(1)), access by index (O(n)).
**Variants:**
- Singly linked list – node has `next`.
- Doubly linked list – node has `prev` and `next`.
- Circular linked list – last node points to the first.
**C Implementation:** Manual memory management with `struct Node` and `malloc()`.

#### 1.4 Stack
**Concept:** LIFO (Last-In-First-Out) structure.
**Operations:** `push()`, `pop()`, `peek()`, all O(1).
**Implementation:** Using array or linked list.
**Use cases:** Function call stacks, undo operations, etc.

#### 1.5 Queue
**Concept:** FIFO (First-In-First-Out) structure.
**Operations:** `enqueue()`, `dequeue()`, all O(1).
**Implementation:** Using circular buffer (array) or linked list.

#### 1.6 Deque (Double-Ended Queue)
**Concept:** Allows insertion and removal at both ends.
**Operations:** `push_front()`, `push_back()`, `pop_front()`, `pop_back()`.
**Implementation:** Circular buffer or doubly linked list.

---

### 🌲 2. Hierarchical / Non-linear Structures

#### 2.1 Binary Tree
**Concept:** A hierarchical structure where each node has up to two children.
**Operations:** Insertion, traversal, deletion.
**Implementation:**
```c
struct Node {
    int data;
    struct Node *left, *right;
};
```
**Traversal:** Recursive preorder, inorder, postorder.

#### 2.2 Binary Search Tree (BST)
**Concept:** A binary tree where left < root < right.  
**Operations:** Search, insert, delete (O(log n) average).  
**Implementation:** Based on Binary Tree, but maintain ordering property.

#### 2.3 Heap (Binary Heap)
**Concept:** A complete binary tree where each node obeys the heap property (min-heap or max-heap).  
**Operations:** Insert (O(log n)), extract-min/max (O(log n)).  
**Implementation:**
- Use array representation of binary tree.
- Parent/child indices:
```
left = 2i + 1
right = 2i + 2
parent = (i - 1)/2
```


#### 2.4 Trie (Prefix Tree)
**Concept:** Tree structure for storing strings by their prefixes.  
**Operations:** Insert/search/delete words (O(length of word)).  
**Implementation:** Each node has an array of child pointers (e.g., size 26 for lowercase letters).

#### 2.5 Graph
**Concept:** A collection of nodes (vertices) connected by edges.  
**Types:** Directed/undirected, weighted/unweighted.  
**Representations:**
- Adjacency List (using linked lists or dynamic arrays)
- Adjacency Matrix (2D array)  
**Implementation:** Use `struct` for vertices and edges.  
**Algorithms:** DFS, BFS, Dijkstra, etc.

---

### 🔑 3. Associative Structures

#### 3.1 Hash Table / Hash Map
**Concept:** Stores key–value pairs, uses a hash function to compute index.  
**Operations:** Insert, lookup, delete (O(1) average).  
**Implementation:**
- Array of buckets.
- Collision resolution: chaining (linked lists) or open addressing (linear probing).

#### 3.2 Set
**Concept:** Collection of unique elements.  
**Implementation:** Backed by hash table (for O(1) average operations) or balanced BST.

---

### ⚖️ 4. Balanced Trees (Advanced, Optional but Powerful)

These are harder but very educational.

#### 4.1 AVL Tree
**Concept:** Self-balancing binary search tree (keeps height difference ≤ 1).  
**Implementation:**
- Requires rotations (LL, RR, LR, RL).
- Each node stores height.

#### 4.2 Red-Black Tree
**Concept:** Another self-balancing BST used in stdlib implementations.  
**Implementation:**
- Each node has a color (red/black).
- Balancing rules enforce approximately balanced height.

#### 4.3 B-Tree / B+ Tree
**Concept:** Used in databases and filesystems, where each node has multiple keys and children.  
**Implementation:** Complex but essential for understanding disk-based indexing.

---

### 📚 5. Miscellaneous / Specialized Structures
- **Union-Find (Disjoint Set):** Efficient structure for grouping and merging sets (used in Kruskal’s algorithm).  
- **Bloom Filter:** Probabilistic data structure for membership tests.  
- **Skip List:** Linked list with additional layers for faster search (O(log n) average).

---

### 🛠️ Recommended Learning Path (Implementation Order in C)
1. Array → Dynamic Array  
2. Singly Linked List → Doubly Linked List  
3. Stack, Queue, Deque  
4. Binary Tree → BST → Heap  
5. Hash Table  
6. Trie  
7. Graph (Adjacency List and Matrix)  
8. AVL Tree or Red-Black Tree (advanced)


## 📁 Project Structure

```
data_structures/
├── include/                # Public headers (project-wide API)
│   ├── data_structures.h           # Master include header
│   └── *.h                 # Optional module headers (created with --add)
│
├── src/                    # Source files (.c) implementing functionality
│   ├── internal/           # Private modules (not part of public API)
│   │   └── *.c, *.h
│   ├── main.c              # Main entry point of the program
│   ├── data_structures.c           # Core logic of the project
│   └── *.c                 # Optional module implementation (created with --add)
│
├── test/                   # Unit tests using Unity framework
│   ├── unity/              # Unity test framework sources
│   ├── test_data_structures.c
│   └── test_*.c            # Additional test files per module
│
├── lib/                    # External or third-party libraries (if any)
│
├── doc/                    # Documentation and design notes
│
├── build/                  # Compiled output
│   ├── objs/               # Object files (.o)
│   ├── depends/            # Dependency files (.d)
│   ├── results/            # Test results
│   └── data_structures.out         # Built demo binary
│
├── .gitignore              # Git ignore rules
├── compile_commands.json   # Compilation database for LSPs and tools
├── makefile                # Build and test automation
└── README.md               # This file
```

---

## ⚙️ Build & Run

To build and run the demo:

```bash
make run
```

To build and run tests:

```bash
make test
```

To clean all build artifacts:

```bash
make clean
```

---

## 🧩 Adding Modules

Add a new module (e.g., `math_utils`):

```bash
make_project_v2.sh --add math_utils
```

This creates:

```
include/math_utils.h
src/math_utils.c
```

and automatically includes it in your master header `data_structures.h`.

For private modules:

```bash
make_project_v2.sh --add-private internal_utils
```

This creates:

```
src/internal/internal_utils.c
src/internal/internal_utils.h
```

Private modules are not included in the public header and are intended for internal-only use.

---

## 🧠 Notes

- **Public modules**: Headers live under `include/`.
- **Private helpers** (optional): Can be placed under `src/internal/` and are not part of the public API.
- The entry point is `src/main.c`, which includes `data_structures.h`.

