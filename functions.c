#include <stdio.h>
#include <string.h>
#include "functions.h"


//Manhattan distance = |x1-x2| + |y1-y2|
int calculateDistance(Position a, Position b){

    int dx = a.x - b.x;
    int dy = a.y - b.y;

    if (dx<0){
        dx = -dx;
    }if (dy<0){
        dy = -dy;
    }
    return dx + dy;

}


//10x10 board and the information of both players
void printBoard(const Player *player1, const Player *player2){

    char board[10][10];
    const Pokemon *pokemon1;
    const Pokemon *pokemon2;
    
    for (int row = 0; row < 10; row++)
    {
        for ( int col = 0; col < 10; col++)
        {
            board[row][col] = '.';
        }
    }
    
    board[player1->position.y][player1->position.x] = '1';
    board[player2->position.y][player2->position.x] = '2';
    
    printf("\n  ");
    for (int col = 0; col < 10; col++) {
        printf("%d ", col);
    }
    printf("\n");
    
    for (int row = 0; row < 10; row++) {
        printf("%d ", row);
        for (int col = 0; col < 10; col++) {
            printf("%c ", board[row][col]);
        }
        printf("\n");
    }

    //currentIndex starts at 1, so the current Pokemon is at (currentIndex - 1).
    pokemon1 = &player1->Pokemons[player1->currentIndex - 1];
    pokemon2 = &player2->Pokemons[player2->currentIndex - 1];

    printf("\n1: %-15s HP %d/%d (%d,%d)\n", pokemon1->name, pokemon1->currentHP, pokemon1->maxHP, player1->position.x, player1->position.y);
    printf("2: %-15s HP %d/%d (%d,%d)\n", pokemon2->name, pokemon2->currentHP, pokemon2->maxHP, player2->position.x, player2->position.y);
    printf("Distance: %d\n", calculateDistance(player1->position, player2->position));
}


//prints a message and appends it to the summary of the round 
void logEvent (char *summary, const char *text){
    
    int used = (int)strlen(summary);

    printf("%s\n", text);

    if (used >= 199){
        return;       
    }
    if (used == 0){
        snprintf(summary, 200, "%s", text);
    }else{
        snprintf(summary + used, 200-used, " - %s", text);
    }
}


int hasAlivePokemon(const Player *player) {
    for (int i = 0; i < 6; i++) {
        if (player->Pokemons[i].currentHP > 0) {
            return 1;
        }
    }
    return 0;
}


static double getMultiplier(const Type *attackType, const Type *defenderType) {
    int i;

    for (i = 0; i < 19; i++) {
        if (strcmp(attackType->effects[i].defName, defenderType->name) == 0) {
            return attackType->effects[i].multiplier;
        }
    }
    return 1;
}


//performs one attack with the selected move 
static int attackOnce(Player *attacker, Player *defender, int moveIndex, char *summary) {
    Pokemon *atk = &attacker->Pokemons[attacker->currentIndex - 1];
    Pokemon *def = &defender->Pokemons[defender->currentIndex - 1];
    const Move *move = &atk->moves[moveIndex];
    int distance = calculateDistance(attacker->position, defender->position);
    double attackStat, defenseStat, stab, damage;
    int damageInt;
    char text[200];
    
    if (distance > move->range) {
        snprintf(text, sizeof(text), "%s is out of range! (distance %d, range %d)", move->name, distance, move->range);
        logEvent(summary, text);
        return 0;
    }

    //physical moves attack/defense, special moves spAtk/spDef
    if (move->category == PHYSICAL) {
        attackStat = atk->attack;
        defenseStat = def->defense;
    } else {
        attackStat = atk->spAtk;
        defenseStat = def->spDef;
    }
    if (defenseStat < 1) {
        defenseStat = 1;    
    }
    
    stab = 1.0;
    if (strcmp(move->type.name, atk->types[0].name) == 0 ||
        strcmp(move->type.name, atk->types[1].name) == 0) {
        stab = 1.5;
    }

    //damage = power * attack/defense * typeEffect1 * typeEffect2 * STAB

    damage = move->power * (attackStat / defenseStat) *
             getMultiplier(&move->type, &def->types[0]) *
             getMultiplier(&move->type, &def->types[1]) * stab;
    damageInt = (int)damage;
    def->currentHP -= damageInt;

    snprintf(text, sizeof(text), "%s used %s (%d damage) on %s", atk->name, move->name, damageInt, def->name);
    logEvent(summary, text);
    
    if (def->currentHP <= 0) {
        def->currentHP = 0;
        snprintf(text, sizeof(text), "%s fainted!", def->name);
        logEvent(summary, text);
        return 1;
    }
    return 0;
}


//after a Pokemon faints, the first Pokemon of the player with currentHP greater than 0 becomes the current Pokemon.
static void sendNextPokemon(Player *player, char *summary) {
    int i;
    char text[200];

    for (i = 0; i < 6; i++) {
        if (player->Pokemons[i].currentHP > 0) {
            player->currentIndex = i + 1;
            snprintf(text, sizeof(text), "%s sent out %s", player->name, player->Pokemons[i].name);
            logEvent(summary, text);
            return;
        }
    }
}


//applies the attacks of a round
void applyDamage(Player *player1, Player *player2, int attack1, int moveIndex1, int attack2, int moveIndex2, char *summary) {

    int speed1 = player1->Pokemons[player1->currentIndex - 1].speed;
    int speed2 = player2->Pokemons[player2->currentIndex - 1].speed;
    int fainted1 = 0;
    int fainted2 = 0;

    //faster pokemon attacks first (player1 if the speeds are equal), fainted pokemon cannot attack.
    if (speed1 >= speed2) {
        if (attack1) {
            fainted2 = attackOnce(player1, player2, moveIndex1, summary);
        }
        if (attack2 && !fainted2) {
            fainted1 = attackOnce(player2, player1, moveIndex2, summary);
        }
    } else {
        if (attack2) {
            fainted1 = attackOnce(player2, player1, moveIndex2, summary);
        }
        if (attack1 && !fainted1) {
            fainted2 = attackOnce(player1, player2, moveIndex1, summary);
        }
    }

    //Fainted Pokemon are replaced after both attacks are finished.  
    if (fainted1) {
        sendNextPokemon(player1, summary);
    }
    if (fainted2) {
        sendNextPokemon(player2, summary);
    }
}




