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
    Player player1;
    Player player2;

    initialize(types, &moves, &moveCount, &pokemons, &pokemonCount, &player1, &player2);
    

    //INITIALİZE test
    printf("%s: ", player1.name);
    for (int i = 0; i < 6; i++){
        printf("%s ", player1.Pokemons[i].name);
    }
    printf("| index %d pos (%d,%d)\n", player1.currentIndex, player1.position.x, player1.position.y);
    
    printf("%s: ", player2.name);
    for (int i = 0; i < 6; i++){
        printf("%s ", player2.Pokemons[i].name);
    }
    printf("| index %d pos (%d,%d)\n", player2.currentIndex, player2.position.x, player2.position.y);

    free(moves);
    free(pokemons);

return 0;
}