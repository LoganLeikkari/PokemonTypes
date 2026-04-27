#ifndef POKEMONSERVER_H /* define for no multiple inclusion*/
#define POKEMONSERVER_H /* defines the macro*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <arpa/inet.h> /* includes*/
#define MAX_POKEMON 1600 /* define the max number of pokemon*/
#define MAX_NAME_LENGTH 50 /* define the max length of a pokemons name*/
#define MAX_TYPE_LENGTH 15 /* define the max length of a pokemons type*/
#define MAX_LEGENDARY_LENGTH 10 /* define the max length of the legendary status*/
#define SERVER_PORT 80 /* port number of the server*/

typedef struct /* structure for the pokemon data*/
{
    int number; /* pokemon number*/
    char name[MAX_NAME_LENGTH]; /* name of the pokemon*/
    char type1[MAX_TYPE_LENGTH]; /* name of the first type of the pokemon*/
    char type2[MAX_TYPE_LENGTH]; /* name of the second type of the pokemon*/
    int total; /* base stat total*/
    int hp; /* hp stat*/
    int attack; /* attack stat*/
    int defense; /* defene stat*/
    int sp_attack; /* special attack stat*/
    int sp_defense; /* special defense stat*/
    int speed; /* speed stat*/
    int generation; /* generation of the pokemon*/
    char legendary[MAX_LEGENDARY_LENGTH]; /* whether pokemon is a legendary pokemon or not*/
} Pokemon; /* name of the structure */

void loadPokemonStats(const char *filename); /* function to load the pokemon data*/
void* handleClient(void* arg); /* function to handle the connection to the client*/

#endif