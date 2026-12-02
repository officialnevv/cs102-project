# CS102 — Tic-Tac-Toe (C++ Console Game)

[![Build Windows Executable](https://github.com/officialnevv/cs102-project/actions/workflows/build.yml/badge.svg)](https://github.com/officialnevv/cs102-project/actions/workflows/build.yml)

A two-player console Tic-Tac-Toe game written in C++ for CS102 (Programming 1), with automated Windows `.exe` builds powered by GitHub Actions.

## Downloads & Docs

- **Windows Executable (auto-rebuilt by GitHub Actions):** [Download `tic_tac_toe.exe`](https://github.com/officialnevv/cs102-project/releases/latest/download/tic_tac_toe.exe)
- **Project Presentation:** [docs/tic_tac_toe_presentation.pptx](docs/tic_tac_toe_presentation.pptx)

## Repository Structure

```text
cs102-project/
├── .github/workflows/build.yml        # Rebuilds & releases tic_tac_toe.exe on push
├── docs/tic_tac_toe_presentation.pptx # 14-slide project presentation
├── .gitignore
├── README.md
└── tic_tac_toe.cpp                    # C++ source code
```

## Features

- 3×3 `char board[3][3]` grid with clean console rendering (`initBoard`, `printBoard`)
- Crash-proof `1–9` position input validation that blocks invalid characters, out-of-range numbers, and occupied cells (`isValid`, `getMove`)
- Single-loop row/column + diagonal win detection (`checkWin`) and draw detection (`isDraw`)
- Replay prompt with screen clear (`askReplay`)

## Build & Run Locally

```powershell
g++ -Wall -Wextra -Werror tic_tac_toe.cpp -o tic_tac_toe.exe
.\tic_tac_toe.exe
```
