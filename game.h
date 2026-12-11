#ifndef GAME_H
#define GAME_H

#include "structs.h"

void playRound(Player *player1, Player *player2, RoundLog *log, int roundNumber);
void game(Player *player1, Player *player2);
void freeMemory(Move **moves, Pokemon **pokemons);

#endif