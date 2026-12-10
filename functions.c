#include <stdio.h>
#include <string.h>
#include "functions.h"


//distance = |x1-x2| + |y1-y2|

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
//tahta 10x10  emptycells = '.'  
//Player1 cell = 1  Player2 cell = 2
//playerın altında mevcut pokemonName, mevcutHP/maxHP, position, oyuncular arası distance yazdır

void printBoard(const Player *player1, const Player *player2){

    char board[10][10];
    const Pokemon *pokemon1;
    const Pokemon *pokemon2;

    //empty boardı '.' yla doldur
    for (int row = 0; row < 10; row++)
    {
        for ( int col = 0; col < 10; col++)
        {
            board[row][col] = '.';
        }
    }

    board[player1->position.y][player1->position.x] = '1';
    board[player2->position.y][player2->position.x] = '2';


    //column numbers
    printf("\n  ");
    for (int col = 0; col < 10; col++) {
        printf("%d ", col);
    }
    printf("\n");

    // every row starts with its row number 
    for (int row = 0; row < 10; row++) {
        printf("%d ", row);
        for (int col = 0; col < 10; col++) {
            printf("%c ", board[row][col]);
        }
        printf("\n");
    }

    //infolar
    pokemon1 = &player1->Pokemons[player1->currentIndex - 1];
    pokemon2 = &player2->Pokemons[player2->currentIndex - 1];
    printf("\n1: %-15s HP %d/%d (%d,%d)\n", pokemon1->name, pokemon1->currentHP, pokemon1->maxHP, player1->position.x, player1->position.y);
    printf("2: %-15s HP %d/%d (%d,%d)\n", pokemon2->name, pokemon2->currentHP, pokemon2->maxHP, player2->position.x, player2->position.y);
    printf("Distance: %d\n", calculateDistance(player1->position, player2->position));
}



