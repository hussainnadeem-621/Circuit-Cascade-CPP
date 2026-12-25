# Circuit Cascade
![C++](https://img.shields.io/badge/Language-C%2B%2B-blue)
![Standard](https://img.shields.io/badge/Standard-C%2B%2B17-purple)
![Platform](https://img.shields.io/badge/Platform-Console-orange)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)
![Course](https://img.shields.io/badge/Course-Programming%20Fundamentals-red)

A C++ terminal puzzle game built for the first-semester Programming Fundamentals Lab at FAST-NUCES, Chiniot-Faisalabad Campus.

Rotate and swap wires on an **8 × 8 grid** to carry power from a source to a battery. Once a battery lights up, every powered wire is replaced. If the new wires complete another circuit, you score again without spending another move. That chain reaction is a *cascade*.

**Start with Phase 3** to play with a saved leaderboard. Phase 2 lets you explore the same puzzle before the code was split into functions.

## Two versions of the game

| Feature | Phase 2 | Phase 3 |
| --- | --- | --- |
| Game rules | Three levels, hints, scoring and cascades | Same core rules |
| Program structure | Game logic inside `main()` | Functions for input, board logic, hints, scoring and file handling |
| Leaderboard | Top five wins during the current session | Top five wins across sessions |
| Storage | In memory | Local `highscores.txt` file |
| Testing | Four built-in test boards | Same four boards for comparing behavior |

## Build and run

Each source file contains its own `main()`. **Build one file at a time.** Neither version needs an external graphics library or a separate asset folder.

### Visual Studio on Windows

1. Create an **Empty Project** for C++.
2. Right-click **Source Files** and select **Add → Existing Item**.
3. Select the file beginning with `PH3_` or `PH2_`.
4. Press **Ctrl + F5** to start the game.
5. To keep both versions in one solution, create a separate project for each and set the one you want to play as the startup project.

### Terminal with g++

Open a terminal in the directory containing the submitted source files. Both versions were tested with C++17.

**Phase 3**

```bash
g++ -std=c++17 PH3_26F0595_26F0621_Saroosh_Hussain.cpp -o phase3
./phase3
```

**Phase 2**

```bash
g++ -std=c++17 PH2_26F0595_26F0621_Saroosh_Hussain.cpp -o phase2
./phase2
```

In Windows PowerShell with MinGW, use `.\phase3.exe` or `.\phase2.exe` to launch the game.

## Your first game

Enter a name of 1–20 characters using letters, digits and spaces. Include at least one letter and avoid leading or trailing spaces.

Choose **1 → Play a level**, then **1 → First Spark**. The source is on the left edge of row 4 and the battery is on the right. Follow the powered wires from the source. Look for a gap where a quarter turn or a swap could connect two branches.

The main menu also offers **2** for instructions, **3** for high scores and **0** to exit.

| Level | Source (row, column) | Batteries | Moves | Hints | Target |
| --- | --- | ---: | ---: | ---: | ---: |
| 1 · First Spark | (4, 1) | 1 | 25 | 3 | 400 |
| 2 · Twin Cells | (5, 1) | 2 | 22 | 3 | 1,000 |
| 3 · Power Grid | (4, 4) | 3 | 20 | 2 | 1,800 |

You can select any level from the level menu. Reaching **one battery** is enough to trigger scoring. Powering several batteries in the same stage earns a bonus for each.

### Controls

Rows and columns run from **1 to 8**. Enter the row first, then the column.

| Command | Example | Effect |
| --- | --- | --- |
| `R row col` | `R 4 2` | Rotate the wire at row 4, column 2 clockwise by 90°. |
| `S row col dir` | `S 4 2 R` | Swap (4, 2) with its right neighbor (4, 3). |
| `H` | `H` | Request a hint from the level's allowance. |
| `HELP` | `HELP` | Display the command list and board legend. |
| `Q` | `Q`, then `Y` | Leave the level without saving the current run. |

Swap directions are `U` (up), `D` (down), `L` (left) and `R` (right). A valid rotation or swap costs one move. Hints, help and rejected commands cost no moves.

### Reading the board

| Tile | Open sides | Behavior |
| --- | ---: | --- |
| Straight | 2 | Connects opposite sides. |
| Corner | 2 | Connects adjacent sides. |
| T-junction | 3 | Splits a path into branches. |
| Cross | 4 | Can be swapped. Rotating it would leave the same shape. |
| Source `S` | 4 | Fixed starting point for power. |
| Battery `B` | 4 | Fixed destination that triggers scoring when reached. |

Two neighboring tiles connect only if **both have an arm facing the shared edge**. A wire pointing right needs a matching left-facing arm on the next tile.

Yellow shows powered wires, white shows connected wires without power and a red arm marks a powered loose end. A powered battery turns green. The board also marks powered wires with `*`.

## Scoring and cascades

For each stage, the game counts all powered wires, including branches off the path to the battery. The source and batteries are excluded from the wire count.

**Stage points** = (powered wires × 10 × multiplier) + (powered batteries × 100)

| Example stage | Wires | Batteries | Multiplier | Points |
| --- | ---: | ---: | ---: | ---: |
| Initial circuit | 9 | 1 | ×1 | 190 |
| First cascade | 6 | 1 | ×2 | 220 |
| Second cascade | 8 | 1 | ×3 | 340 |

This example earns **750 points in one move**. Only the wire points are multiplied. The multiplier stays at ×3 from stage 3 onward, and one move can produce up to 10 stages.

The game replaces powered wires after each stage and checks the board again. Unpowered wires, the source and the batteries stay in place. A new move starts at ×1.

Reach the target before running out of moves to win. Each unused move then adds **10 points**. For example, winning with 750 points and 4 moves left gives a final score of **790**.

## Phase 2 — Building the game

Phase 2 implements the full game loop inside `main()`. The main challenge is keeping the board, power state, score and move count consistent as tiles change.

1. **Generate the board.** Place the fixed source and batteries, then fill the remaining cells with randomly rotated wires. The selection weights are 30% straight, 35% corner, 25% T-junction and 10% cross. Random generation allows up to 500 attempts to find a starting board without a completed circuit.
2. **Track connections.** Two 2D arrays store tile types and rotations. A separate Boolean grid records which cells receive power.
3. **Validate a move.** Reject attempts to move fixed tiles, rotate a cross, swap outside the board or exchange two wires with identical openings.
4. **Trace power.** Start at the source and visit connected neighbors using a queue. Mark each visited cell so a loop of wires cannot count the same tile twice.
5. **Resolve the turn.** Score completed circuits, replace powered wires and check for cascades. Display the updated board or the level result.
6. **Rank wins.** Keep the five highest winning scores in memory. Closing the program clears this table.

## Phase 3 — Functions and persistent scores

Phase 3 separates the game into functions so the same connection rules can be used when creating boards, checking player moves and evaluating hints.

| Function | Responsibility |
| --- | --- |
| `startLevel()` | Create a random starting board or load a built-in test board. |
| `findNetwork()` | Trace power with breadth-first search and count powered wires and batteries. |
| `sameShape()` | Compare tile openings to detect swaps that would leave the board unchanged. |
| `handleCommand()` | Process the player's input and decide what happens next. |
| `tryHintMove()` and `findHint()` | Simulate moves and choose a suggestion. |
| `replacePowered()` and `resolveCascades()` | Replace powered wires, apply multipliers and accumulate points. |
| `playLevel()` | Manage a level from setup through victory, defeat or quitting. |
| `addHighScore()`, `loadHighScores()` and `saveHighScores()` | Rank winning scores and manage the local leaderboard. |

### How hints work

The game tries candidate moves on copies of the board. It returns the first move it finds that completes a circuit. If no move immediately reaches a battery, it looks for the move that adds the most powered wires to the current network.

A hint evaluates **one move ahead**. It cannot predict the random replacement tiles or guarantee the highest possible cascade score.

### How scores are saved

Phase 3 reads `highscores.txt` from the program's working directory. A missing file is fine on the first run. The game writes the file when a winning score enters the top five across all levels. Equal scores keep the earlier entry first.

The first line contains the number of entries. Each entry uses two lines, one for the player's name and one for the score and level number. For example, a file with two wins could contain the following.

```text
2
Player One
1950 3
Player Two
790 1
```

If the file fails validation, the game displays a warning and starts with an empty table. The file stores leaderboard results only. Quitting a level discards the unfinished board.

## Reproduce a circuit in both phases

Both source files include four fixed test boards. Use this quick check to compare the two implementations.

1. In a local copy of either file, change `const int DEV_TEST = 0;` to `const int DEV_TEST = 1;` and rebuild.
2. Start **First Spark** and enter `H`. The expected hint is `S 3 4 D`.
3. Enter `S 3 4 D` to swap the wire at (3, 4) with the one below it at (4, 4).
4. Check the first scoring line. Both versions produced the following result during testing.

```text
CIRCUIT! Stage 1: 9 tiles x 10 x1 + 1 battery x 100 = 190 points
```

The starting layout is fixed, but replacement wires can vary. Compare the first stage before checking any later cascades. Values `2`, `3` and `4` select the other test boards. Restore `DEV_TEST` to `0` and rebuild for normal play.

## Troubleshooting

- **Multiple definitions of main** — Compile each phase separately. In Visual Studio, keep only one phase in each project.
- **Unexpected color codes** — Use a terminal that supports ANSI colors. In Phase 3, you can also set `useColours` to `false` in `main()` and rebuild.
- **Scores missing after restarting** — Check that you launched Phase 3 from the same working directory and that the program can write to it.

## Gameplay Preview

### Main Menu
![Main Menu](screenshots/main-menu.png)

### Level Selection
![Level Selection](screenshots/levels.png)

### Gameplay
![Gameplay](screenshots/gameplay.png)

### Hint System
![Hint System](screenshots/hint.png)

### Circuit and Cascade
![Cascade](screenshots/cascade.png)

### High Scores
![High Scores](screenshots/highscores.png)
