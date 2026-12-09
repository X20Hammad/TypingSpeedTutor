# Typing Speed Tutor Game

COAL Semester Project (CS-226L), Air University Islamabad, Fall 2026. Group 8.
Written in x86 assembly (MASM) using the Irvine32 library.

## Team

| Member | Role | File they own |
|---|---|---|
| Abdul Moiz | Team Lead and Integration | main.asm, data.inc |
| Hammad Ali | Core Logic and Algorithms | logic.inc |
| Sufyan Kamran | Input / Output and User Interface | ui.inc |
| Zaryab Hayat | File Handling, Testing and Report | fileio.inc, sentences.txt, docs/ tests |

## How to build and run

1. Install Visual Studio with the C++ desktop workload and set up MASM with the Irvine32 library (Irvine32 project template, as used in the lab).
2. Open the Irvine32 project template in Visual Studio and add `main.asm` to the project. The `.inc` files are included by `main.asm`, so only `main.asm` needs to be added to the build.
3. Keep `data.inc`, `ui.inc`, `logic.inc`, `fileio.inc`, `sentences.txt` in the same folder as `main.asm`.
4. Build and run with Ctrl+F5. The program reads `sentences.txt` and `scores.dat` from the project folder.

## Project layout

| File | Purpose |
|---|---|
| main.asm | Main loop and game flow |
| data.inc | Shared constants and variables |
| ui.inc | Menu, typing round screen, result, leaderboard display |
| logic.inc | Sentence picking, WPM, accuracy, leaderboard insert |
| fileio.inc | Load word bank, load and save scores |
| sentences.txt | Word bank, 24 sentences in 3 levels (put it in the same folder as the project file) |
| scores.dat | Leaderboard, created automatically after the first round |
| docs/INTERFACES.md | Procedure names, registers and file formats everyone must follow |
| docs/PROPOSAL.md | Problem statement, features, flowchart, roles |
| docs/TESTING.md | Test-case table and debugger screenshot checklist |
| docs/REPORT_OUTLINE.md | Section plan for the final report |

## How to play

Choose a level from the menu, type the sentence shown. Green means correct, red means a mistake. Esc ends the round. Your WPM and accuracy are shown at the end and the top 5 scores are saved.

## Working rules

- Edit only your own file. Ask Abdul Moiz before changing `data.inc` or `main.asm`.
- Commit often with a clear message. Every member needs commits.
- Every procedure has a comment block saying what it receives and returns.

## References

- Kip Irvine, Assembly Language for x86 Processors
- Irvine32 library documentation
- AI tool use is declared in the project report.
