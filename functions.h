#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "structs.h"

int calculateDistance(Position a, Position b);
void printBoard(const Player *player1, const Player *player2);

void logEvent(char *summary, const char *text);
int hasAlivePokemon(const Player *player);
void applyDamage(Player *player1, Player *player2, int attack1, int moveIndex1, int attack2, int moveIndex2, char *summary);


#endif