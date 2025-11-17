# data_structures

A C project with unit tests using Unity

---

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

