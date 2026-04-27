#include "pokemonserver.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <arpa/inet.h> /* includes for program to function*/

Pokemon pokemonList[MAX_POKEMON]; /* array that stores the pokemon stats*/
int numPokemon = 0; /* number of pokemon currently loaded*/
pthread_mutex_t lock; /* mutex lock for multithreading*/

void loadPokemonStats(const char *name) /* loads the pokemon stats from the csv*/
{
    FILE *file; /* file pointer*/
    while (1) { /* infinite loop to get csv*/
        file = fopen(name, "r"); /* open the file entered*/
        if (file) break; /* if the file is opened, break*/
        printf("Pokemon file is not found. Please enter the name of the file again: "); /* prompt for new file name*/
        scanf("%s", name); /* scan the new file*/
    }
    char line[512]; /* buffer for every line from the file*/
    fgets(line, sizeof(line), file);  /* skip the header*/
    while (fgets(line, sizeof(line), file) && numPokemon < MAX_POKEMON) /* read all the pokemon stats*/
    {
        char *tokens[13]; /* create array for the stats*/
        char *token; /* pointer for tokens*/
        token = strtok(line, ","); /* tokenize the first stat*/
        int i = 0;
        while (token && i < 13) { /* go through every stat*/
            tokens[i++] = token;
            token = strtok(NULL, ","); /* moves to the next stat*/
        }

        if (i >= 12) /* make sure the stats are there*/
        {
            Pokemon *p = &pokemonList[numPokemon]; /* pointer to the next pokemon in teh array*/
            p->number = atoi(tokens[0]); /* parses the pokemons number*/
            strncpy(p->name, tokens[1], MAX_NAME_LENGTH); /* copies the pokemon name*/
            strncpy(p->type1, tokens[2], MAX_TYPE_LENGTH); /* copies the first pokemon type*/
            strncpy(p->type2, (i >= 4 && strlen(tokens[3]) > 0) ? tokens[3] : "", MAX_TYPE_LENGTH); /* copies the second pokemon type or sets as empty string if the pokemon is single typed*/
            p->total = atoi(tokens[4]); /* parses the base stat total*/
            p->hp = atoi(tokens[5]); /* parses the hp*/
            p->attack = atoi(tokens[6]); /* parses the attack*/
            p->defense = atoi(tokens[7]); /* parses the defense*/
            p->sp_attack = atoi(tokens[8]); /* parses the special attack*/
            p->sp_defense = atoi(tokens[9]); /* parses the special defense*/
            p->speed = atoi(tokens[10]); /* parses the speed*/
            p->generation = atoi(tokens[11]); /* parses the pokemons generation*/
            strncpy(p->legendary, (i == 13) ? tokens[12] : "False", MAX_LEGENDARY_LENGTH); /* copies if the pokemon is a legendary*/
            numPokemon++; /* increment the number of pokemon*/
        }
    }
    fclose(file); /* close the file*/
}

void* handleClient(void* arg) /* handles the client in new terminal*/
{
    int clientSocket = *(int*)arg; /* client socket descriptor*/
    free(arg); /* free the allocated memory for the socket*/
    char buffer[1024]; /* buffer for the client*/
    int bytes = recv(clientSocket, buffer, sizeof(buffer) - 1, 0); /* get the bytes*/
    if (bytes <= 0) { /* if no bytes were gotten*/
        printf("Client disconnected or failed receiving data.\n"); /* print telling user so*/
        close(clientSocket); /* close the socket*/
        return NULL; /* exit*/
    }

    buffer[bytes] = '\0'; /* null terminate the string*/
    buffer[strcspn(buffer, "\r\n")] = 0; /* removes newlines*/
    printf("Received query: %s\n", buffer); /* print the query received from the client*/

    char response[8192] = ""; /* stores the response*/
    for (int i = 0; i < numPokemon; i++) /* go through every single pokemon*/
    {
        char *type1 = pokemonList[i].type1; /* initialize first type*/
        char *type2 = pokemonList[i].type2; /* initialize second type*/
        type2[strcspn(type2, "\r\n")] = 0; /* removes newline from second type*/

        if (strcmp(type1, buffer) == 0 || strcmp(type2, buffer) == 0) /* check if the pokemon is of the type inputted*/
        {
            char tempBuff[512]; /* temporary buffer to store the pokemon stats*/
            snprintf(tempBuff, sizeof(tempBuff), "%d,%s,%s,%s,%d,%d,%d,%d,%d,%d,%d,%d,%s\n", /* print the stats*/
                pokemonList[i].number, pokemonList[i].name, type1, strlen(type2) > 0 ? type2 : " ", pokemonList[i].total,
                pokemonList[i].hp, pokemonList[i].attack, pokemonList[i].defense, pokemonList[i].sp_attack,
                pokemonList[i].sp_defense, pokemonList[i].speed, pokemonList[i].generation, pokemonList[i].legendary);
            strcat(response, tempBuff); /* appends the stats, now in the correct format, to the response*/
        }
    }

    if (strlen(response) == 0) { /* if there isnt any pokemon in the type*/
        strcpy(response, "No Pokemon exist for this type.\n"); /* print message telling so*/
    }

    send(clientSocket, response, strlen(response), 0); /* sends the response to the client*/
    shutdown(clientSocket, SHUT_WR); /* shuts down the transmission*/
    close(clientSocket); /* closes the socket*/
    return NULL; /* exits*/
}

int main() { /* main*/
    char file[100]; /* stores the name of the file*/
    printf("Enter Pokemon CSV filename: "); /* prompt user for the file*/
    scanf("%s", file); /* scans the file and stores it*/
    loadPokemonStats(file); /* call loadPokemonStats*/

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0); /* creates the server socket*/
    struct sockaddr_in serverAddr = { .sin_family = AF_INET, .sin_port = htons(80), .sin_addr.s_addr = INADDR_ANY }; /* setup address*/
    int i = bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)); /* bind the socket*/
    if (i < 0) { /* check if the socket is binded*/
        printf("eek! couldn't bind socket\n");
        exit(-1);
    }
    i = listen(serverSocket, 5); /* listen*/
    if (i < 0) { /* check if the listening worked*/
        printf("eek! couldn't listen\n");
        exit(-1);
    }

    printf("PPS has started. Listening on localhost 127.0.0.1:80...\n"); /* message telling that the server has started*/
    while (1) /* infinite loop*/
    {
        int clientSocket = accept(serverSocket, NULL, NULL); /* client socket that accepts the connection*/
        pthread_t thread; /* creates the thread*/
        int *newSocket = malloc(sizeof(int)); /* allocates memory for the new socket*/
        *newSocket = clientSocket; /* stores the client socket */
        pthread_create(&thread, NULL, handleClient, (void*)newSocket); /* creates a thread for the client*/
        pthread_detach(thread); /* detaches the thread*/
    }
    close(serverSocket); /* closes the server socket*/
    return 0;
}
