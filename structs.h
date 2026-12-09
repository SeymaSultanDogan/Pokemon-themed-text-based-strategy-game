#ifndef STRUCTS_H
#define STRUCTS_H


typedef struct TypeEffect{
    char atkName[50];
    char defName[50];
    double multiplier;
}TypeEffect;

typedef struct Type{
    char name[50];
    TypeEffect effects[19];
}Type;

typedef enum MoveCategory{
    PHYSICAL,
    SPECIAL
}MoveCategory;

typedef struct Move{
    char name[50];
    Type type;
    MoveCategory category;
    int power;
    int range;
}Move;

typedef struct Position{
    int x;  //(0-9 sütun)
    int y;  //(0-9 satır)
}Position;

typedef struct Pokemon{
    char name[50];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[4];
}Pokemon;

typedef struct Player{
    char name[50];
    Pokemon Pokemons[6];
    int currentIndex;
    Position position;
}Player;

typedef struct RoundLog{
    int roundNumber;
    char summary[200];  
}RoundLog;

#endif

