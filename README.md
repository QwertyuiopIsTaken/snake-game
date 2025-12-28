# snake-game
The Snake game implemented in C using the Windows console that is run in the terminal.

## Installation

1. Install and setup MinGW (GCC)
2. Use `gcc snake.c -o snake`
3. Then run `snake`

## Controls / Commands

* **W,A,S,D**: (Moves up, left, down, right) Controls the snake's movements
* **R**: Restarts the game after it is over
* **X**: Exit the program

## How it works

* The snake is stored as an array of segments (SnakePart)
* Movement is time-based, not input-based
* Keyboard input is non-blocking using `kbhit()`
* The snake grows by increasing its length after eating food
* The board is drawn every frame (150 ms)
