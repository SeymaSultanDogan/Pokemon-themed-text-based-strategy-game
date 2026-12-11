#include <stdio.h>
#include <stdlib.h>

#include "structs.h"
#include "initialize.h"
#include "game.h"


int main(void){

    Type types[18];
    Move *moves = NULL;
    int moveCount = 0;
    Pokemon *pokemons = NULL;
    int pokemonCount = 0;
    Player player1;
    Player player2;
    RoundLog tempLog;

    initialize(types, &moves, &moveCount, &pokemons, &pokemonCount, &player1, &player2);
    

    //playRound test 
    playRound(&player1, &player2, &tempLog, 1);
    printf("Summary: %s\n", tempLog.summary);


    free(moves);
    free(pokemons);

return 0;
}