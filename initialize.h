#ifndef INITIALIZE_H
#define INITIALIZE_H

#include "structs.h"
#include <stdio.h>


void initializeTypes(Type Types[]);
Type findType(Type types[], const char *name);
int countLines(FILE *file);
void initializeMoves(Move **moves, int *moveCount, Type types[]);
void pickUnique(int indices[], int count, int limit);
void initializePokemons(Pokemon **pokemons, int *pokemonCount, Type types[], Move *moves, int moveCount);

void initialize(Type types[], Move **moves, int *moveCount, Pokemon **pokemons, int *pokemonCount, Player *player1, Player *player2);

#endif