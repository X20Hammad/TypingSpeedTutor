Typing Speed Tutor Game is a console-based typing trainer written entirely in x86 assembly language (MASM) using the Irvine32 library. It was built as the semester project for Computer Organization and Assembly Language Lab (CS-226L) at Air University Islamabad, Fall 2026, by Group 8.

The program shows a sentence and checks every character as the user types it. Correct characters turn green and mistakes turn red. When the sentence is finished, it calculates words per minute (WPM) and accuracy, shows them on a result screen, and records the score in a top 5 leaderboard saved to a file.

Features:

Three difficulty levels: short words, sentences, and sentences with numbers and symbols
Random sentence selection from a word bank loaded from sentences.txt (24 sentences)
Character-by-character checking with immediate colour feedback
Timing with GetMseconds, with WPM and accuracy calculated using integer MUL and DIV
Top 5 leaderboard, sorted with a bubble sort and stored in scores.dat
Handles a missing sentence file or score file without crashing

Project structure

File	Purpose
main.asm	Main loop and game flow
data.inc	Shared constants and variables
logic.inc	Sentence picking, WPM, accuracy, leaderboard sorting
ui.inc	Menu, typing screen, result and leaderboard display
fileio.inc	Loading the word bank, loading and saving scores
docs/	Procedure interfaces, proposal, test cases, report outline

Team

Abdul Moiz: Team Lead and Integration
Hammad Ali: Core Logic and Algorithms
Sufyan Kamran: Input / Output and User Interface
Zaryab Hayat: File Handling, Testing and Report

Build and run
Open the project in Visual Studio with the MASM build customization and the Irvine32 library set up for the x86 platform, then build and run (Ctrl+F5). Keep sentences.txt in the project folder. Full steps are in the README.

The README already has the team table and build steps, so use the About line and topics in GitHub's settings. Paste the longer text into the README only if you want a more complete intro there.
