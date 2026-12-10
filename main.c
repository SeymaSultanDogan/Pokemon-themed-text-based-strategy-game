#include <stdio.h>
#include <stdlib.h>
#include "structs.h"
#include "initialize.h"
#include "functions.h"

int main(void){

    Type types[18];
    Move *moves = NULL;
    int moveCount = 0;
    Pokemon *pokemons = NULL;
    int pokemonCount = 0;
    Player player1;
    Player player2;

    initialize(types, &moves, &moveCount, &pokemons, &pokemonCount, &player1, &player2);
    

    //Board test
    printBoard(&player1, &player2);


    free(moves);
    free(pokemons);

return 0;
}