#include <stdio.h>
#include <stdlib.h>
#include "structs.h"
#include "initialize.h"

int main(void){

    Type types[18];
    Move *moves = NULL;
    int moveCount = 0;

    initializeTypes(types);
    initializeMoves(&moves, &moveCount, types);

    //initializeMove test 
    printf("moveCount: %d\n", moveCount);
    printf("%s %s %d range %d\n", moves[0].name, moves[0].type.name, moves[0].power, moves[0].range);
    free(moves);

return 0;
}