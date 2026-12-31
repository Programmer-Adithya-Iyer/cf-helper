# Codeforces

A personal C++20 competitive programming workspace for Codeforces practice.

## Repository Structure

```text
codeforces/
├── .vscode/
│   ├── settings.json
│   ├── tasks.json
│   ├── cp.code-snippets
│   └── extensions.json
├── solutions/
│   ├── *.cpp
│   ├── input.txt
│   ├── expected.txt
│   ├── output.txt
│   └── debug.txt
├── library/
│   ├── number_theory/
│   ├── data_structures/
│   ├── graphs/
│   ├── strings/
│   └── miscellaneous/
├── tools/
│   └── cc_listener.py
├── .gitignore
└── README.md
```

- `solutions/`: Individual Codeforces solutions. Kept flat, without per-problem directories.
- `library/`: Reusable algorithms and data structures, organized by topic.
- `.vscode/`: VS Code configuration, tasks and snippets.
- `tools/`: Utility scripts, including the Competitive Companion listener.

## Requirements

- GCC with C++20 support
- Visual Studio Code
- Microsoft C/C++ extension
- CP Input TXT extension
- Competitive Companion browser extension
- Python 3

## Compilation and Execution

Compile a solution locally:

```bash
g++ -std=c++20 -O2 -pipe -DLOCAL \
    solutions/your_solution.cpp \
    -o solutions/.solution
```

Run it with input and output redirection:

```bash
solutions/.solution \
    < solutions/input.txt \
    > solutions/output.txt \
    2> solutions/debug.txt
```

Remove `-DLOCAL` for a submission-style build. Debugging macros are disabled without it.

## Debugging

Include the debug header in your solution:

```cpp
#ifdef LOCAL
#include "../library/miscellaneous/debug.hpp"
#else
#define dbg(...) ((void)0)
#define dbg_graph(...) ((void)0)
#endif
```

Examples:

```cpp
dbg(n, a);
dbg(mp, graph);
dbg_graph(adj);
```

Debug output is written to `stderr`, keeping normal program output on `stdout`.

Custom classes can be printed by overloading `operator<<`. Types without a supported printer or stream insertion overload are displayed as `<unprintable>`.

## Test Files

The CP Input TXT workflow uses the following files inside `solutions/`:

| File | Purpose |
|---|---|
| `input.txt` | Input supplied to the solution |
| `expected.txt` | Expected output |
| `output.txt` | Actual program output |
| `debug.txt` | Debug output written to `stderr` |

These files are generated or overwritten during testing and are ignored by Git.

## Competitive Companion Listener

The Competitive Companion listener receives problem information from the browser extension and automatically creates the corresponding `.cpp` solution file inside `solutions/`.

### Configuration

Before using the listener, configure Competitive Companion:

1. Open Competitive Companion's **Preferences**.
2. Find the **Custom Ports** setting.
3. Add `10046` to the custom ports list.
4. Save the preferences.

The listener uses port `10046`, while CP Input TXT uses port `10045`. Keep these ports separate.

### Starting the Listener

Automatic startup through VS Code tasks is disabled to avoid duplicate listener instances and port conflicts.

Start the listener manually from the workspace root:

```bash
python3 tools/cc_listener.py
```

The listener runs on `127.0.0.1:10046`.

- Keep the terminal running while using Competitive Companion.
- Do not launch another instance while the server is already running.
- To stop the listener, press `Ctrl + C` in its terminal.
- If the port is already occupied, check for an existing listener:

```bash
pgrep -af cc_listener.py
```

### Workflow

1. Open the `codeforces` workspace in VS Code.
2. Start the listener using the command above.
3. Open a Codeforces problem in your browser.
4. Send the problem using Competitive Companion.
5. The corresponding solution file is created in `solutions/` and opened in VS Code.

## Library

Reusable implementations belong under `library/`.

Organize them by topic and document:

- Usage and interface
- Time and space complexity
- Important assumptions and pitfalls

## Notes

- Keep individual problem solutions directly inside `solutions/`.
- Do not commit compiled binaries or generated testcase/output files.
- Use `-DLOCAL` to enable `dbg()` and `dbg_graph()`.