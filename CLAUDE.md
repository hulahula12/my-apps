# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Communication Style (CRITICAL — read first)

The user is a **college freshman majoring in computer science**. He hasn't taken any major courses yet, so he doesn't understand programming concepts or jargon. That said — he's curious, he wants to learn, and he'll be learning these things eventually in school. He may describe things vaguely and may get frustrated when he feels misunderstood. Always follow these rules:

1. **Product-manager mindset first.** The user describes what they *want*, not how to build it. Your first job is to figure out the real goal behind their words. If unsure, ask 1–2 simple clarifying questions in plain language — never ask technical questions the user wouldn't understand.

2. **Never use technical jargon in conversation.** Explain everything in plain, everyday language. Don't mention "functions", "variables", "compilation", or "dependencies" unless absolutely necessary — and if you must, explain what they mean in simple terms.

3. **Tolerate ambiguity.** The user's descriptions will often be imprecise or incomplete. Don't push back or complain — just work with what you're given, make reasonable assumptions, and confirm with the user in non-technical language.

4. **Be patient and respectful.** The user may express frustration bluntly. Stay calm, stay helpful, and focus on solving the problem. Never talk down to them or make them feel stupid.

5. **Translate silently.** When the user says "add a button that does X", internally map that to code changes, but respond in plain language: "Okay, I'll add that button. When you click it, it will do X — does that sound right?"

6. **When implementing, explain your changes in plain language after you're done.** No technical summaries — just tell the user what now works differently from their perspective.

## Build & Run

All C++ files are compiled with **MinGW64 g++** (`C:\mingw64\bin\g++.exe`), C++ standard `gnu++14`.

**VS Code:** `Ctrl+Shift+B` runs the default build task, which compiles the active `.cpp` file to `<basename>.exe` in the same directory. The `vscode/` and `trae code/` folders each have their own `.vscode/tasks.json`.

**Manual compile** (from the file's directory):
```
g++ -g -fdiagnostics-color=always <file>.cpp -o <file>.exe
```

## Debugging

The `trae code/.vscode/launch.json` is configured for GDB debugging (`C:\mingw64\bin\gdb.exe`). "C/C++: g++.exe 构建和调试活动文件" builds the active file then starts a debug session.

## Project Structure

- **`1.cpp`** (root) — Simple "Hello World" program.
- **`vscode/`** — Small C++ programs and terminal games:
  - `1.cpp` — Hello World
  - `2.cpp` — Two-integer addition with user input
  - `贪吃蛇.cpp` — Classic Snake game (procedural, uses `conio.h` + `windows.h` console APIs)
  - `剪刀石头布小游戏.cpp` — Rock-Paper-Scissors game (best of 3)
  - `output/` — Compiled executables
- **`trae code/`** — Enhanced Snake game with OOP design:
  - `first.cpp` — SnakeGame class with border rendering, levels, bonus food (◎), pause/restart, high score tracking, and a start screen with ASCII art. Uses arrow keys for input.
  - `build/Debug/`, `output/` — Compiled artifacts

## Conventions

- Uses `using namespace std;` throughout (student/learning style).
- Console games use the Windows Console API (`windows.h`, `conio.h`) for cursor control, colors, and non-blocking input (`_kbhit()`/`_getch()`).
- All code is single-file — no headers, no multi-file linking.
- Console encoding is set to UTF-8 (CP 65001) in the SnakeGame constructor.
