# Pokemon Themed Text-Based Strategy Game

Computer Programming III final project written in C.

Two players fight on a 10 x 10 board with six random Pokemon each. The game ends when one player
has no Pokemon left. The winner and the battle history are displayed at the end.

## Game Rules

- Each player has six random Pokemon, and each Pokemon has four random moves.
- In every round, each player chooses one action:
  - **Attack:** Select one of the four moves. The attack hits only if the
    distance to the opponent is not greater than the range of the move
    (Physical: 2, Special: 4).
  - **Change Pokemon:** Select one of your Pokemon that still has HP.
  - **Move:** enter the target cell as `x y` (0-9), 1 to 3 steps away.
- Order of a round: Change Pokemon, then move, then attack. In move and attack,
  the faster Pokemon goes first.
- A player who changes Pokemon or moves cannot attack in that round.
- A fainted Pokemon is replaced automatically by the next Pokemon with HP.

## Project Files

- `main.c` - Creates the variables and starts the game.
- `structs.h` - Struct and enum definitions.
- `initialize.c / initialize.h` - Reads the input files and creates the players.
- `functions.c / functions.h` - Board, distance and damage functions.
- `game.c / game.h` - Round, game loop, battle history and memory release.
- `types.txt`, `moves.txt`, `pokemon.txt` - Input files must be in the project directory.

## Compilation

```
gcc -Wall -Werror -Wextra *.c -o project
```

## Running the Game

On Windows (PowerShell):

```
.\project
```

On Linux or macOS:

```
./project
```

The files `types.txt`, `moves.txt` and `pokemon.txt` must be in the same
folder as the program.

Şeyma Sultan Doğan
