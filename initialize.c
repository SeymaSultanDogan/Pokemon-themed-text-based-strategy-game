#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "structs.h"
#include "initialize.h"

//initializeType Function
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
//initializeMoves Function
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



void pickUnique(int indices[], int count, int limit)
{
    if (limit < count)
    {
        printf("Error: not enough elements to choose from\n");
        exit(1);
    }

    int i = 0;
    while (i < count)
    {
        int candidate = rand() % limit;
        int duplicate = 0;

        for (int j = 0; j < i; j++)
        {
            if (indices[j] == candidate)
            {
                duplicate = 1;
            }
        }

        if (!duplicate)
        {
            indices[i] = candidate;
            i++;
        }
    }
}


static Type makeNoneType(Type types[])
{
    Type none;
    strcpy(none.name, "None");

    for (int i = 0; i < 19; i++)
    {
        strcpy(none.effects[i].atkName, "None");
        strcpy(none.effects[i].defName, i < 18 ? types[i].name : "None");
        none.effects[i].multiplier = 1.0;
    }

    return none;
}

//initializePokemons Functions
void initializePokemons(Pokemon **pokemons, int *pokemonCount, Type types[], Move *moves, int moveCount)
{
    FILE *file = fopen("pokemon.txt", "r");
    if (file == NULL){
        printf("Error: pokemon.txt could not be opened\n");
        exit(1);
    }

    *pokemonCount = countLines(file);

    *pokemons = malloc(*pokemonCount * sizeof(Pokemon));
    if (*pokemons == NULL){
        printf("Error: memory allocation failed for pokemons\n");
        fclose(file);
        free(*pokemons);
        exit(1);
    }

    for (int i = 0; i < *pokemonCount; i++)
    {
        Pokemon *p = &(*pokemons)[i];
        char type1[50];
        char type2[50];

        if (fscanf(file, "%49s %49s %49s %d %d %d %d %d %d",
                p->name, type1, type2, &p->maxHP, &p->attack,
                &p->defense, &p->spAtk, &p->spDef, &p->speed) != 9)
        {
            printf("Error: pokemon.txt is invalid\n");
            fclose(file);
            free(*pokemons);
            exit(1);
        }

        p->types[0] = findType(types, type1);
        if (strcmp(type2, "-") == 0){
            p->types[1] = makeNoneType(types);
        }
        else{
            p->types[1] = findType(types, type2);
        }

        p->currentHP = p->maxHP;

        int indices[4];
        pickUnique(indices, 4, moveCount);
        for (int j = 0; j < 4; j++){
            p->moves[j] = moves[indices[j]];
        }
    }

    fclose(file);
}



//INITIALIZE function 
void initialize(Type types[], Move **moves, int *moveCount, Pokemon **pokemons, int *pokemonCount, Player *player1, Player *player2){

    srand(time(NULL));

    initializeTypes(types);
    initializeMoves(moves, moveCount, types);
    initializePokemons(pokemons, pokemonCount, types, *moves, *moveCount);

    //Player1 ve PLayer2 yi başlat isim ver. 
    strcpy(player1->name, "Ash");
    strcpy(player2->name, "Gary");

    //rastgele pokemons ata , rand fonksiyonunu kullan 
    //0 ile pokemonCount-1 arasında rastgele 6 index, bu 6 indexe karşılık gelen Pokemonları Pokemons dizisine ata .
    
    int indices[6];

    pickUnique(indices, 6, *pokemonCount);
    for (int i = 0; i < 6; i++){
        player1->Pokemons[i] = (*pokemons)[indices[i]];
    }

    pickUnique(indices, 6, *pokemonCount);
    for (int i = 0; i < 6; i++){
        player2->Pokemons[i] = (*pokemons)[indices[i]];
    }

    //currentIndex 1 olarak başlat. 
    //oyuncular tahtanın zıt taraflarında bulunmalı .
    //Player1 position (0,4) - Player 2 position (9,4)

    player1->currentIndex = 1;
    player2->currentIndex = 1;

    player1->position.x = 0;
    player1->position.y = 4;

    player2->position.x = 9;
    player2->position.y = 4;
}

