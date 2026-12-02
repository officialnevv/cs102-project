# CS102 Project - Tic-Tac-Toe

Our CS102 (Programming 1) project: a simple two-player Tic-Tac-Toe game written in C++.

## Files
- `tic_tac_toe.cpp` - game source code
- [docs/tic_tac_toe_presentation.pptx](docs/tic_tac_toe_presentation.pptx) - project presentation slides

## Download
You can download the latest compiled Windows `.exe` directly from [Releases](https://github.com/officialnevv/cs102-project/releases/latest/download/tic_tac_toe.exe). It rebuilds automatically with GitHub Actions whenever `tic_tac_toe.cpp` changes.

## Build & Run Locally
If you have `g++` installed:

```bash
g++ tic_tac_toe.cpp -o tic_tac_toe.exe
./tic_tac_toe.exe
```

## How to Play
Players take turns choosing a cell from `1` to `9`:

```text
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

First player to get 3 in a row (row, column, or diagonal) wins. After each match, enter `y` to play again or `n` to exit.
