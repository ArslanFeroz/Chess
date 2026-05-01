# Chess

This project is a simple terminal-based chess game written in C++ for Linux.

The main idea of the project is not just chess itself, but showing how multiple processes can communicate with each other using pipes. The game has a controller process and two player processes, one for white and one for black.

This project only works on Linux because it uses Linux/Unix system calls such as fork(), pipe(), dup2(), exec(), read(), write(), and /dev/tty.

---

## Project Overview

The game is split into three programs:

- cont.cpp  -> Main controller program
- white.cpp -> White player interface
- black.cpp -> Black player interface

The controller keeps the actual chess board and validates the moves. The white and black programs display the board and take input from the user.

The communication between these programs is handled using pipes.

---

## How It Works

1. The controller creates pipes.
2. It forks two child processes.
3. One child process runs the white player program.
4. The other child process runs the black player program.
5. The controller sends the board to the current player.
6. The player enters a move.
7. The move is sent back to the controller.
8. The controller validates and applies the move.
9. Turns continue until a king is captured or the move limit ends.

---

## Features

- Terminal-based chess board
- Separate processes for white and black players
- Inter-process communication using pipes
- Move validation for:
  - Pawns
  - Rooks
  - Bishops
  - Knights
  - Queen
  - King
- Colored board display in terminal
- Turn-based gameplay
- Basic win condition when a king is captured
- Tie condition if move limit ends

---

## Platform Requirement

This project is made for Linux/Ubuntu.

It will not run directly on Windows because it depends on Unix/Linux-specific system calls and terminal behavior.

---

## Move Format

Moves are entered using chess-style coordinates without spaces.

Example:

E2E4

This means:

- Move piece from E2
- Move it to E4

Another example:

G1F3

---

## How to Compile

Open terminal in the project folder and compile all three files:

```bash
g++ white.cpp -o white
g++ black.cpp -o black
g++ cont.cpp -o cont
```

---

## How to Run

First make sure all three executables are in the same folder.

Then run the controller:

```bash
./cont
```

The controller will automatically start the white and black programs using exec.

---

## Files

```text
.
├── cont.cpp
├── white.cpp
├── black.cpp
└── README.md
```

---

## Controls

There are no special controls. Just enter moves in this format:

```text
SourceDestination
```

Example:

```text
E2E4
```

---

## Notes

- White pieces are represented using lowercase letters.
- Black pieces are represented using uppercase letters.
- Empty squares are represented using `-`.
- The game currently has a limited number of turns.
- The project focuses more on process communication and OS concepts than full chess rules.
- Advanced chess rules like check, checkmate, castling, en passant, and pawn promotion are not fully implemented.

---

## Learning Purpose

This project was mainly built to practice:

- Process creation using fork()
- Pipe-based communication
- Input/output redirection using dup2()
- Executing child programs using exec()
- Basic chess move validation
- Terminal-based display handling

---
