#ifndef POKEMONCLIENT_H /* define for no multiple inclusion*/
#define POKEMONCLIENT_H /* defines the macro*/
#define MAX_NAME_LENGTH 50 /* define the max length of a pokemons name*/
#define MAX_TYPE_LENGTH 15 /* define the max length of a pokemons type*/
#define MAX_LEGENDARY_LENGTH 10 /* define the max length of the legendary status*/
#define MAX_RESULTS 1600 /* define the max number of pokemon able to be in the results*/

typedef struct /* structure for the pokemon data*/
{
    int number; /* pokemon number*/
    char name[MAX_NAME_LENGTH]; /* name of the pokemon*/
    char type1[MAX_TYPE_LENGTH]; /* name of the first type of the pokemon*/
    char type2[MAX_TYPE_LENGTH]; /* name of the second type of the pokemon*/
    int total; /* base stat total*/
    int hp; /* hp stat*/
    int attack; /* attack stat*/
    int defense; /* defense stat*/
    int sp_attack; /* special attack stat*/
    int sp_defense; /* special defebse stat*/
    int speed; /* speed stat*/
    int generation; /* generation of the pokemon*/
    char legendary[MAX_LEGENDARY_LENGTH]; /* whether pokemon is a legendary pokemon or not*/
} Pokemon; /* name of teh structure */

#endif
