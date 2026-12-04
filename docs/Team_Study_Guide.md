# CS102 Team Study & Whiteboard (tldraw) Guide — P3: Tic-Tac-Toe

Use this guide when teaching the project to your 4 teammates on **tldraw** (or a whiteboard) and rehearsing for your **Discussion Table (Dec 12–16, 2026)**.

---

## 1. Whiteboard / tldraw Sketch Blueprint

Draw these **3 simple diagrams** on tldraw first so every teammate sees the big picture before reading any C++ code:

### Sketch A: Two Views of the Same 3×3 Board
Draw two 3×3 grids side by side:

```text
What the PLAYER types (1–9):       What C++ stores in char board[3][3]:
  1 | 2 | 3                          [0][0] | [0][1] | [0][2]
 ---+---+---                         -------+--------+-------
  4 | 5 | 6                          [1][0] | [1][1] | [1][2]
 ---+---+---                         -------+--------+-------
  7 | 8 | 9                          [2][0] | [2][1] | [2][2]
```

Write the conversion formula right between them:
- `r = (pos - 1) / 3`  *(row: integer division by 3)*
- `c = (pos - 1) % 3`  *(col: remainder mod 3)*
- **Live trace example on tldraw:** Pick `pos = 6` → `6 - 1 = 5` → `5 / 3 = 1`, `5 % 3 = 2` → `board[1][2]`.

---

### Sketch B: Game Loop Flow (Draw Boxes & Arrows)

```mermaid
flowchart TD
    A["main(): do-while (askReplay())"] --> B["char board[3][3]; initBoard(board); currentPlayer = 'X'"]
    B --> C["while (true): printBoard(board)"]
    C --> D["pos = getMove(board, currentPlayer) -> calls isValid()"]
    D --> E["Place X or O at board[(pos-1)/3][(pos-1)%3]"]
    E --> F{"checkWin(board, currentPlayer)?"}
    F -- "true" --> G["printBoard + print Winner + break"]
    F -- "false" --> H{"isDraw(board)?"}
    H -- "true" --> I["printBoard + print Draw + break"]
    H -- "false" --> J["Swap 'X' <-> 'O' (ternary ? :)"]
    J --> C
    G --> K{"askReplay(): y -> cls / n -> exit"}
    I --> K
    K -- "y / Y" --> B
    K -- "n / N" --> L["Thanks for playing! return 0"]
```

---

### Sketch C: Why `string` Input Beats `int` and `char` (3-Column Table)

| Input Type | What happens if someone types `"abc"` or `"12"`? | Verdict |
| :--- | :--- | :--- |
| `int pos` | `"abc"` breaks `cin` → **infinite loop** (needs `<limits>`/`cin.clear()`, outside CS102) | Avoid |
| `char ch` | `"12"` plays `'1'` for X, then leaks `'2'` directly into O's turn | Avoid |
| `string input` | Safely reads the whole word; `input.length() == 1 && isValid(...)` catches everything | **Used** |

---

## 2. Member-by-Member Teaching & Viva Prep

### Member 1 — Board Setup & Display (`initBoard`, `printBoard`)
- **Code:** [tic_tac_toe.cpp L6–L18](file:///c:/Users/user0/Desktop/CS102/tic_tac_toe.cpp#L6-L18) | **Presents:** Slides 4–5
- **Draw on tldraw:** A 3×3 grid full of `' '` spaces (`initBoard`), then draw the `" X | O |  "` and `"---+---+---"` lines showing why `if (r < 2)` skips the divider after Row 2.
- **Explain line by line:**
  - `initBoard(char board[3][3])` uses nested `for` loops (`r` 0..2, `c` 0..2) to set every cell to `' '`.
  - `printBoard(const char board[3][3])` loops over rows `0..2`, prints the 3 cells separated by `" | "`, and prints `"---+---+---"` only when `r < 2`.
- **Top 3 Viva Questions & Answers:**
  1. *Why is `board` `const` in `printBoard` but not in `initBoard`?*
     → `initBoard` modifies the array, while `printBoard` only reads it — `const` prevents accidental edits.
  2. *Why doesn't `initBoard` return `board`?*
     → In C++, arrays passed to functions are modified directly in memory (and C++ functions cannot return raw arrays).
  3. *Why didn't you declare `char board[3][3];` inside `initBoard`?*
     → Local variables are destroyed when a function returns, so `main()` wouldn't have a board left to play on.

---

### Member 2 — Input & Validation (`isValid`, `getMove`)
- **Code:** [tic_tac_toe.cpp L20–L40](file:///c:/Users/user0/Desktop/CS102/tic_tac_toe.cpp#L20-L40) | **Presents:** Slides 6–7
- **Draw on tldraw:** Draw `input = "5"` → `input[0] - '0'` (ASCII `53 - 48 = 5`) → `(5-1)/3 = 1`, `(5-1)%3 = 1` → `board[1][1]`. Also draw `"12"` failing `input.length() == 1`.
- **Explain line by line:**
  - `isValid` rejects `pos < 1 || pos > 9`, converts `pos` to `(r, c)`, and returns `true` only if `board[r][c] == ' '`.
  - `getMove` loops forever until valid: reads `string input`, converts `input[0] - '0'`, and returns `pos` only if `input.length() == 1 && isValid(board, pos)`.
- **Top 3 Viva Questions & Answers:**
  1. *How does `input[0] - '0'` turn `'5'` into the integer `5`?*
     → Characters use ASCII codes (`'0'` = 48, `'5'` = 53). Subtracting `'0'` gives `53 - 48 = 5`.
  2. *Why check `input.length() == 1`?*
     → Without it, `"12"` or `"5abc"` would only inspect `input[0]` (`'1'` or `'5'`) and falsely accept the move.
  3. *Why `1–9` instead of `0–2` row and column?*
     → Easier for players to type one number, while still storing everything in a 2D `board[3][3]` array via `/ 3` and `% 3`.

---

### Member 3 — Win Detection (`checkWin`)
- **Code:** [tic_tac_toe.cpp L42–L52](file:///c:/Users/user0/Desktop/CS102/tic_tac_toe.cpp#L42-L52) | **Presents:** Slide 8
- **Draw on tldraw:** Draw 4 mini 3×3 boards side by side and shade the winning line in each: Row `i`, Col `i`, Main Diagonal `(0,0)-(1,1)-(2,2)`, Anti-Diagonal `(0,2)-(1,1)-(2,0)`.
- **Explain line by line:**
  - `for (int i = 0; i < 3; i++)` checks Row `i` (`board[i][0..2]`) and Column `i` (`board[0..2][i]`) in a single pass.
  - Two extra `if`s check the main diagonal and anti-diagonal. If none of the 8 lines match `currentPlayer`, returns `false`.
- **Top 3 Viva Questions & Answers:**
  1. *Why are there 8 checks total?*
     → There are 3 rows + 3 columns (checked by the loop `i = 0, 1, 2`) + 2 diagonals = 8 possible winning lines.
  2. *Why do the diagonals stay outside the `for` loop?*
     → There are only 2 diagonals, not 3, so checking them directly once after the loop is cleaner.
  3. *What happens as soon as one `if` is true?*
     → `return true;` exits `checkWin` immediately without checking the remaining lines.

---

### Member 4 — Draw Detection & Replay (`isDraw`, `askReplay`)
- **Code:** [tic_tac_toe.cpp L54–L77](file:///c:/Users/user0/Desktop/CS102/tic_tac_toe.cpp#L54-L77) | **Presents:** Slides 9–10
- **Draw on tldraw:** Draw a 3×3 board with 8 filled cells and 1 `' '` cell showing `isDraw` stopping early at `return false;`. Next to it draw `y/Y -> system("cls") + true`, `n/N -> false`, anything else -> loop again.
- **Explain line by line:**
  - `isDraw` scans all 9 cells; the instant it sees `' '`, it returns `false`. Only if all 9 cells are non-empty does it return `true`.
  - `askReplay` loops until the user enters `y`/`Y` (clears console with `system("cls")` and returns `true`) or `n`/`N` (returns `false`).
- **Top 3 Viva Questions & Answers:**
  1. *What if Player X wins on the 9th move — won't `isDraw` return `true`?*
     → No, because `main()` checks `checkWin` **first** and hits `break;` before `isDraw` is ever called.
  2. *Which header gives us `system("cls")`?*
     → `#include <cstdlib>`.
  3. *Why use `string choice` in `askReplay` instead of `char`?*
     → So typing a word like `"maybe"` prints `"Invalid choice!"` once instead of 5 times.

---

### Member 5 — Main Game Loop & Integration (`main`)
- **Code:** [tic_tac_toe.cpp L79–L109](file:///c:/Users/user0/Desktop/CS102/tic_tac_toe.cpp#L79-L109) | **Presents:** Slides 1–3, 11–14 (Intro, Flow, `main`, Demo/Q&A)
- **Draw on tldraw:** Draw two nested boxes: outer box = `do { ... } while (askReplay());` (one full game + reset), inner box = `while (true) { ... }` (one turn per loop, `break;` jumps out to `askReplay()`).
- **Explain line by line:**
  - Outer `do-while` creates a fresh `board[3][3]`, resets it with `initBoard(board)`, and sets `currentPlayer = 'X'`.
  - Inner `while (true)` prints the board, reads a valid move via `getMove`, writes `currentPlayer` to `board[(pos - 1) / 3][(pos - 1) % 3]`, checks `checkWin` / `isDraw` (using `break` on end), and flips `'X'` ↔ `'O'` using the ternary operator.
- **Top 3 Viva Questions & Answers:**
  1. *Why use `do-while` instead of `while` for the replay loop?*
     → Because the players should always play at least one round before being asked `"Play again?"`.
  2. *Why use `break;` instead of `return 0;` when someone wins?*
     → `return 0;` would quit the entire program immediately; `break;` exits only the inner round loop so `askReplay()` still runs.
  3. *How does `currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';` work?*
     → It's the ternary operator: if `currentPlayer` is `'X'`, it becomes `'O'`; otherwise it becomes `'X'`.

---

## 3. 5-Minute Presentation & Live Demo Run-of-Show

### Speaker Order (14 Slides)
1. **Member 5** (Slides 1–3): Introduce team, project overview, and show how all 5 modules connect.
2. **Member 1** (Slides 4–5): Walk through `initBoard` and `printBoard`.
3. **Member 2** (Slides 6–7): Walk through `isValid`, `getMove`, and the `1–9` math + `string` input safety.
4. **Member 3** (Slide 8): Walk through `checkWin` and the 4 winning patterns.
5. **Member 4** (Slides 9–10): Walk through `isDraw` and `askReplay` (`system("cls")`).
6. **Member 5** (Slides 11–14): Walk through `main()`, sample run, summary, and run the **Live Demo**.

### Live Demo Script (Type These Exact Inputs)
Run `.\tic_tac_toe.exe` in front of the instructor and type:
1. **`abc`** → shows invalid input is caught cleanly with no crash.
2. **`0`** → shows out-of-range `0` is rejected.
3. **`1`** → X takes top-left.
4. **`1`** → shows overwriting an occupied cell is blocked.
5. **`2`**, **`5`**, **`3`**, **`9`** → X wins diagonally (`Player X wins!`).
6. **`y`** → clears the console and starts a fresh round (`system("cls")`).
7. **`n`** *(after showing the clean reset, or finish a quick draw)* → prints `Thanks for playing!`.
