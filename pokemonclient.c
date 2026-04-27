#include "pokemonclient.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h> /* includes for program to function */
#define MAX_FILES_SAVED 50 /* number of files a user can make at a time*/

Pokemon savedResults[MAX_RESULTS]; /* array that stores the results of a search*/
char savedFiles[MAX_FILES_SAVED][50]; /* array that stores the file names*/
int numSaved = 0; /* keeps track of how many pokemon are saved in the results*/
int numFiles = 0; /* keeps track of how many files have been saved in the session*/

int parsePokemonLine(const char *line, Pokemon *p) /* function to parse a line into a Pokemon struct*/
{
    char buffer[512]; /* buffer for manipulation*/
    strncpy(buffer, line, sizeof(buffer)); /* copies the line to the buffer*/
    buffer[sizeof(buffer) - 1] = '\0'; /* null termination*/
    char *tokens[13]; /* array that holds the 13 pokemon attributes*/
    char *token = strtok(buffer, ","); /* splits the line with commas*/
    int i = 0; /* initialize i to start at 0*/

    while (token && i < 13) { /* while loop to store each of the tokens*/
        tokens[i++] = token; /* stores the token*/
        token = strtok(NULL, ","); /* moves to next token*/
    }
    if (i < 13) return 0; /* return 0 when there isnt 13 tokens (single typed pokemon)*/

    p->number = atoi(tokens[0]); /* parses the number of the pokemon*/
    strncpy(p->name, tokens[1], MAX_NAME_LENGTH); /* copies the name*/
    strncpy(p->type1, tokens[2], MAX_TYPE_LENGTH); /* copies the first type*/
    strncpy(p->type2, tokens[3], MAX_TYPE_LENGTH); /* copies the second type*/
    p->total = atoi(tokens[4]); /* parses the base stat total*/
    p->hp = atoi(tokens[5]); /* parses the hp*/
    p->attack = atoi(tokens[6]); /* parses the attack value*/
    p->defense = atoi(tokens[7]); /* parses the defense value*/
    p->sp_attack = atoi(tokens[8]); /* parses the special attack value*/
    p->sp_defense = atoi(tokens[9]); /* parses the special defense value*/
    p->speed = atoi(tokens[10]); /* parses the speed*/
    p->generation = atoi(tokens[11]); /* parses the generation*/
    strncpy(p->legendary, tokens[12], MAX_LEGENDARY_LENGTH); /* copies if the pokemon is a legendary*/

    return 1; /* returns 1 if successful parse*/
}

void searchType() /* function to search pokemon based on inputted type*/
{
    char type[MAX_TYPE_LENGTH]; /* pokemon type*/
    printf("Enter type: "); /* prompt for type*/
    scanf("%s", type); /* scan input and set as type*/

    int mySocket = socket(AF_INET, SOCK_STREAM, 0); /* creates socket*/
    if (mySocket < 0) { /* make sure socket can be opened*/
        printf("eek! couldn't open socket\n"); /* print message and exit if socket cant be opened*/
        exit(-1);
    }
    struct sockaddr_in serverAddr = { .sin_family = AF_INET, .sin_port = htons(80), .sin_addr.s_addr = inet_addr("127.0.0.1") }; /* setup address*/
    int j = connect(mySocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)); /* connect to server*/
    if (j < 0) { /* check if connection was reached*/
        printf("Unable to establish a connection to the PPS, exiting...\n"); /* print message saying that the connection couldnt be made*/
        return; /* exits*/
    }

    send(mySocket, type, strlen(type), 0); /* send the type to the server*/
    shutdown(mySocket, SHUT_WR); /* shutdown the socket*/
    char buffer[8192]; /* buffer for the server*/
    int bytes = recv(mySocket, buffer, sizeof(buffer) - 1, 0); /* receive data from server*/

    if (bytes > 0) /* check if you have data*/
    { 
        buffer[bytes] = '\0'; /* null terminates buffer*/
        printf("Results:\n%s\n", buffer); /* print result from server*/

        char *saveptr; /* pointer for saving*/
        char *line = strtok_r(buffer, "\n", &saveptr); /* tokenizes the buffer by every line*/

        while (line && numSaved < MAX_RESULTS) { /* while loop to go through every line*/
            if (parsePokemonLine(line, &savedResults[numSaved])) { /* parses the line into Pokemon*/
                numSaved++; /* increment the number of pokemon saved*/
            }
            line = strtok_r(NULL, "\n", &saveptr); /* moves to the next line*/
        }

        if (numSaved == 0) { /* check if any pokemon have been saved*/
            printf("No Pokemon found for the type '%s'.\n", type); /* print that no pokemon were found*/
        } else {
            printf("Found Pokemon of type '%s'. Total Pokemon saved = %d\n", type, numSaved); /* prints that the type was found and how many new pokemon were added to the saved results*/
        }
    } else {
        printf("Error receiving data from the server.\n"); /* couldnt get data from the server*/
    }

    close(mySocket); /* close the socket*/
}

void saveResults() /* saves the results of the searches to a file*/
{
    if (numSaved == 0) { /* check if any pokemon are saved*/
        printf("No results from searches, perform a type search first.\n"); /* no pokemon are saved, print message saying so*/
        return; /* exits*/
    }

    char name[30]; /* variable to hold the file name*/
    printf("Enter name of the file you'd like to save the results in: "); /* prompt user to enter the file name to store the results*/
    scanf("%s", name);  /* scan the input and set as name*/
    FILE *file; /* file pointer*/
    while (!(file = fopen(name, "w"))) { /* try open file*/
        printf("Failed to create the new file. Please try again: "); /* prompt user to try a new file name*/
        scanf("%s", name); /* read the new input*/
    }

    fprintf(file, "#,Name,Type 1,Type 2,Total,HP,Attack,Defense,Sp. Atk,Sp. Def,Speed,Generation,Legendary\n"); /* header for the new file*/

    for (int i = 0; i < numSaved; i++) {  /* for every pokemon saved*/
        fprintf(file, "%d,%s,%s,%s,%d,%d,%d,%d,%d,%d,%d,%d,%s\n", /* write every pokemon's stats*/
            savedResults[i].number, savedResults[i].name, savedResults[i].type1,
            strlen(savedResults[i].type2) > 0 ? savedResults[i].type2 : " ",
            savedResults[i].total, savedResults[i].hp, savedResults[i].attack, savedResults[i].defense, savedResults[i].sp_attack,
            savedResults[i].sp_defense, savedResults[i].speed, savedResults[i].generation, savedResults[i].legendary);
    }

    fclose(file); /* close the file*/
    if (numFiles < MAX_FILES_SAVED) { /* check if the max amount of file saved has been reached*/
        strncpy(savedFiles[numFiles++], name, 100); /* savves the file name */
    }

    printf("Saved %d Pokemon to %s\n", numFiles, name); /* confirms the saving was successful*/
    numSaved = 0; /* reset the results*/
}

int main() /* main*/
{
    while (1) /* infinite loop for the menu*/
    {
        int choice; /* choice variable*/
        printf("\nMenu:\n1. Search by type\n2. Save results\n3. Exit\nChoose: "); /* prompt the user for choice from menu*/
        scanf("%d", &choice); /* scan the choice and set as choice*/

        switch (choice) /* switch statement for the choice*/
        {
            case 1: /* if choice is 1*/
                searchType(); /* call searchType function*/
                break;
            case 2: /* if choice is 2*/
                saveResults(); /* call saveResults function*/
                break;
            case 3: /* if choice is 3*/
                printf("\nExiting... You completed %d queries.\n", numFiles); /* exits the program*/
                if (numFiles > 0) { /* if a file has been made*/
                    printf("Files made during session:\n"); /* print the files created*/
                    for (int i = 0; i < numFiles; i++) { /* go through each file*/
                        printf("  - %s\n", savedFiles[i]); /* print the file names*/
                    }
                } else { /* if no files were made*/
                    printf("No files were made during the session.\n"); /* print that no files were made*/
                }
                return 0; /* exit*/
            default: /* if something other than 1, 2, or 3 is inputted*/
                printf("Invalid choice.\n"); /* print telling so*/
        }
    }
}
