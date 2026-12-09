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
