#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "structs.h"
#include "initialize.h"


void initializeTypes(Type *Types) {

    FILE *file = fopen("types.txt", "r");
    if (file == NULL)
    {
        printf("Error: File could not be opened.\n");
        exit(1);
    }

    for (int i = 0; i < 18; i++)
    {
        if (fscanf(file, "%49s", Types[i].name) != 1)
        {
            printf("Error: File has a wrong format.\n");
            fclose(file);
            exit(1);
        }

        for (int j = 0; j < 18; j++)
        {
            strcpy(Types[i].effects[j].atkName, Types[i].name);
            if (fscanf(file, "%49s %lf", Types[i].effects[j].defName, &Types[i].effects[j].multiplier) != 2)
            {
                printf("Error: Invalid file format.\n");
                exit(1);
            }
        }

        strcpy(Types[i].effects[18].atkName, Types[i].name);
        strcpy(Types[i].effects[18].defName, "None");
        Types[i].effects[18].multiplier = 1.0;
    }

    fclose(file); 
}

//moves.txt aç NULL check, countLines satır sayısını bul, moveCount*move bellek ayır , bellek control
//dosyayı oku satırları doldur, range physical=2 special=4

Type findType(Type types[], const char *name) 
{
    for (int i = 0; i < 18; i++)
    {
        if (strcmp(types[i].name, name) == 0){
            return types[i];
        }
    }

    printf("Error: unknown type %s\n", name);
    exit(1);
}

int countLines(FILE *file)
{
    char line[256];
    int count = 0;

    while (fgets(line, sizeof(line), file) != NULL){
        count++;
    }

    rewind(file);
    return count;
}

void initializeMoves(Move **moves, int *moveCount, Type types[]){

    FILE *file = fopen("moves.txt", "r");
    if (file == NULL){
        printf("Error: moves.txt could not be opened\n");
        exit(1);
    }

    *moveCount = countLines(file);

    *moves = malloc(*moveCount * sizeof(Move));
    if (*moves == NULL)
    {
        printf("Error: memory allocation failed for moves\n");
        fclose(file);
        exit(1);
    }
    
    for (int i = 0; i < *moveCount; i++)
    {
        Move *move = &(*moves)[i];
        char typeName[50];
        char category[50];
        double power;

        if (fscanf(file, "%49s %49s %49s %lf", move->name, typeName, category, &power) != 4){
            printf("Error: moves.txt is invalid\n");
            fclose(file);
            free(*moves);
            exit(1);
        }

        move->type = findType(types, typeName);
        move->power = (int) power;

        if (strcmp(category, "Physical") == 0){
            move->category = PHYSICAL;
            move->range = 2;
        }else if (strcmp(category, "Special") == 0){
            move->category = SPECIAL;
            move->range = 4;
        }else{
            printf("Error: category not found\n");
            fclose(file);
            free(*moves);
            exit(1);
        }
    }
    fclose(file);
    
}












