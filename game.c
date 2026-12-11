#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "functions.h"

//geçerli değer girilene kadar number iste 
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

// hedef hücreye geçiş için sayı girişi al distance 1-3 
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

/*
action 1 (attack) = move index (0-3)
action 2 (change) = Pokemon index (0-5)
action 3 (move) = target x, target y
results pointerla döndürülür (bir function 3 value) */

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

//playerı hareket ettirme, hedef hücrede rakip varsa hareket iptal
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

// playRound functionı
void playRound(Player *player1, Player *player2, RoundLog *log, int roundNumber) {
    int action1, arg1a, arg1b = 0;
    int action2, arg2a, arg2b = 0;
    const Pokemon *poke1;
    const Pokemon *poke2;
    char text[200];

    //round kaydını hazırla (numara, emptySummary), boardı yazdır  
    log->roundNumber = roundNumber;
    log->summary[0] = '\0';
    printf("\n========== Round %d ==========\n", roundNumber);
    printBoard(player1, player2);

    //playerların inputları
    askAction(player1, player2, &action1, &arg1a, &arg1b);
    askAction(player2, player1, &action2, &arg2a, &arg2b);
    printf("\n");

    // 1-) pokemondaki değişiklikler ilk olarak uygulanır 
    if (action1 == 2) {
        player1->currentIndex = arg1a + 1;      /* index 1 tabanlı*/
        snprintf(text, sizeof(text), "%s changed Pokemon to %s", player1->name, player1->Pokemons[arg1a].name);
        logEvent(log->summary, text);
    }
    if (action2 == 2) {
        player2->currentIndex = arg2a + 1;
        snprintf(text, sizeof(text), "%s changed Pokemon to %s", player2->name, player2->Pokemons[arg2a].name);
        logEvent(log->summary, text);
    }

    //  2-) hızlı pokemon önce hamle yapar, speedler eşitse player1 hamle yapar 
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

    //saldırılar güncel pozisyonlarla uygulanır. Pokemon değiştiren veya hareket eden oyuncu bu round saldıramaz, çünkü attack parametresi sadece action == 1 iken 1 olur.
    applyDamage(player1, player2, action1 == 1, arg1a, action2 == 1, arg2a, log->summary);
}

//hpsi 0 dan büyük pokemonu kalmadığında player kaybeder, game biter.
//dövüş geçmişini tut. roundLog pointer kullan ,her raundda realloc ile geçmişi bir bir arttır.
//oyun sonu kazananı,dövüş geçmişini yazdır,sonra freele .

//Game function
void game(Player *player1, Player *player2) {
    RoundLog *history = NULL;
    RoundLog *temp;
    const Player *winner;
    int rounds = 0;
    int i;

    //bir playerın hp>0 pokemonu kalmayana kadar roundlar devam eder 
    while (hasAlivePokemon(player1) && hasAlivePokemon(player2)) {

        temp = (RoundLog *)realloc(history, (rounds + 1) * sizeof(RoundLog));
        if (temp == NULL) {
            printf("Error: memory allocation failed for the battle history.\n");
            free(history);
            exit(1);
        }
        history = temp;
        rounds++;

        //yeni eklenen son elemanı (history[rounds-1]) playRound doldurur
        playRound(player1, player2, &history[rounds - 1], rounds);
    }

    // Ayakta pokemonu kalan kazanır
    if (hasAlivePokemon(player1)) {
        winner = player1;
    } else {
        winner = player2;
    }
    printf("\n========== Game over ==========\n");
    printf("The winner is %s!\n", winner->name);

    //Tüm battle geçmişini yazdır 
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










