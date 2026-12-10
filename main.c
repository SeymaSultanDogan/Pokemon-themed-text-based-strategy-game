#include <stdio.h>
#include <stdlib.h>
#include "structs.h"
#include "initialize.h"

int main(void){

    Type types[18];
    Move *moves = NULL;
    int moveCount = 0;
    Pokemon *pokemons = NULL;
    int pokemonCount = 0;

    initializeTypes(types);
    initializeMoves(&moves, &moveCount, types);
    initializePokemons(&pokemons, &pokemonCount, types, moves, moveCount);


    //initializePokemons test
    printf("pokemonCount: %d\n", pokemonCount);
    printf("%s %s/%s HP %d/%d\n", pokemons[3].name, pokemons[3].types[0].name, pokemons[3].types[1].name, pokemons[3].currentHP, pokemons[3].maxHP);
    printf("moves: %s, %s, %s, %s\n", pokemons[3].moves[0].name, pokemons[3].moves[1].name, pokemons[3].moves[2].name, pokemons[3].moves[3].name);

    free(moves);
    free(pokemons);

return 0;
}