#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "functions.h"


static int readNumber(const char *prompt, int min, int max) {
    int value, result, c;

    while (1) {
        printf("%s", prompt);
        result = scanf("%d", &value);
        if (result == EOF) {
            printf("\nNo more input, the program stops.\n");
            exit(1);
        }
        if (result == 1 && value >= min && value <= max) {
            return value;
        }
        if (result != 1) {
            while ((c = getchar()) != '\n' && c != EOF) {
            }
        }
        printf("Invalid input, enter a number between %d and %d.\n", min, max);
    }
}


static Position readTarget(const Player *me, const Player *opponent) {
    Position target;
    int result, c, distance;

    while (1) {
        printf("Please enter target x and y: ");
        result = scanf("%d %d", &target.x, &target.y);
        if (result == EOF) {
            printf("\nNo more input, the program stops.\n");
            exit(1);
        }
        if (result != 2) {
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            printf("Invalid input, enter two numbers.\n");
            continue;
        }
        if (target.x < 0 || target.x > 9 || target.y < 0 || target.y > 9) {
            printf("The cell must be inside the board (0-9).\n");
            continue;
        }
        if (target.x == opponent->position.x &&
            target.y == opponent->position.y) {
            printf("The opponent is on that cell.\n");
            continue;
        }
        distance = calculateDistance(me->position, target);
        if (distance < 1 || distance > 3) {
            printf("The distance must be between 1 and 3 (it is %d).\n", distance);
            continue;
        }
        return target;
    }
}   

    
static void askAction(const Player *me, const Player *opponent, int *action, int *arg1, int *arg2) {

    const Pokemon *current = &me->Pokemons[me->currentIndex - 1];
    Position target;
    int i, choice;

    printf("\n%s, choose your action (%s):\n", me->name, current->name);
    printf("1 - Attack\n2 - Change Pokemon\n3 - Move\n");
    *action = readNumber("Your choice: ", 1, 3);

    if (*action == 1) {
        //4 hamleyi menzilleriyle listele
        for (i = 0; i < 4; i++) {
            printf("%d - %s (range %d)\n", i + 1, current->moves[i].name, current->moves[i].range);
        }
        *arg1 = readNumber("Please select a move: ", 1, 4) - 1;
    } else if (*action == 2) {
        //currentHP > 0 pokemonları listele
        for (i = 0; i < 6; i++) {
            if (me->Pokemons[i].currentHP > 0) {
                printf("%d - %s\n", i + 1, me->Pokemons[i].name);
            }
        }
        do {
            choice = readNumber("Please select a Pokemon to switch: ", 1, 6);
            if (me->Pokemons[choice - 1].currentHP <= 0) {
                printf("That Pokemon has fainted.\n");
            }
        } while (me->Pokemons[choice - 1].currentHP <= 0);
        *arg1 = choice - 1;
    } else {
        target = readTarget(me, opponent);
        *arg1 = target.x;
        *arg2 = target.y;
    }
}


static void applyMove(Player *mover, const Player *other, int x, int y, char *summary) {
    const Pokemon *poke = &mover->Pokemons[mover->currentIndex - 1];
    char text[200];

    if (x == other->position.x && y == other->position.y) {
        snprintf(text, sizeof(text), "%s could not move to (%d,%d), the cell is occupied", poke->name, x, y);
    } else {
        mover->position.x = x;
        mover->position.y = y;
        snprintf(text, sizeof(text), "%s moved to (%d,%d)", poke->name, x, y);
    }
    logEvent(summary, text);
}


void playRound(Player *player1, Player *player2, RoundLog *log, int roundNumber) {
    int action1, arg1a, arg1b = 0;
    int action2, arg2a, arg2b = 0;
    const Pokemon *poke1;
    const Pokemon *poke2;
    char text[200];
    
    log->roundNumber = roundNumber;
    log->summary[0] = '\0';
    printf("\n========== Round %d ==========\n", roundNumber);
    printBoard(player1, player2);
    
    askAction(player1, player2, &action1, &arg1a, &arg1b);
    askAction(player2, player1, &action2, &arg2a, &arg2b);
    printf("\n");
    
    if (action1 == 2) {
        player1->currentIndex = arg1a + 1;      
        snprintf(text, sizeof(text), "%s changed Pokemon to %s", player1->name, player1->Pokemons[arg1a].name);
        logEvent(log->summary, text);
    }
    if (action2 == 2) {
        player2->currentIndex = arg2a + 1;
        snprintf(text, sizeof(text), "%s changed Pokemon to %s", player2->name, player2->Pokemons[arg2a].name);
        logEvent(log->summary, text);
    }
    
    poke1 = &player1->Pokemons[player1->currentIndex - 1];
    poke2 = &player2->Pokemons[player2->currentIndex - 1];
    if (poke1->speed >= poke2->speed) {
        if (action1 == 3) {
            applyMove(player1, player2, arg1a, arg1b, log->summary);
        }
        if (action2 == 3) {
            applyMove(player2, player1, arg2a, arg2b, log->summary);
        }
    } else {
        if (action2 == 3) {
            applyMove(player2, player1, arg2a, arg2b, log->summary);
        }
        if (action1 == 3) {
            applyMove(player1, player2, arg1a, arg1b, log->summary);
        }
    }
    
    applyDamage(player1, player2, action1 == 1, arg1a, action2 == 1, arg2a, log->summary);
}

    
void game(Player *player1, Player *player2) {
    RoundLog *history = NULL;
    RoundLog *temp;
    const Player *winner;
    int rounds = 0;
    int i;
    
    while (hasAlivePokemon(player1) && hasAlivePokemon(player2)) {

        temp = (RoundLog *)realloc(history, (rounds + 1) * sizeof(RoundLog));
        if (temp == NULL) {
            printf("Error: memory allocation failed for the battle history.\n");
            free(history);
            exit(1);
        }
        history = temp;
        rounds++;
    
        playRound(player1, player2, &history[rounds - 1], rounds);
    }
    
    if (hasAlivePokemon(player1)) {
        winner = player1;
    } else {
        winner = player2;
    }
    printf("\n========== Game over ==========\n");
    printf("The winner is %s!\n", winner->name);
    
    printf("\n--- Battle history ---\n");
    for (i = 0; i < rounds; i++) {
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }

    free(history);
    history = NULL;
}


void freeMemory(Move **moves, Pokemon **pokemons) {
    free(*moves);
    *moves = NULL;
    free(*pokemons);
    *pokemons = NULL;
}
    
    