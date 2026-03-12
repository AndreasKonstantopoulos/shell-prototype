#include <iostream>
#include <cstring>
#include "../includes/main.h"
#include "../includes/parse.h"

using namespace std;

int parseSeq(char *input, char **commands){
    int i = 0;
    char str[strlen(input)];
    char *temp;
    strcpy(str, input);
    temp = strtok(str, ";");
    while(temp != NULL){
        commands[i] = new char[strlen(temp)];
        strcpy(commands[i], temp);
        i++;
        temp = strtok(NULL, ";");
    }
    return i;
}


// seperate a user given command. Returns an array with the individual commands seperated by |
int parsePipe(char *input, char **commands){
    int i = 0;
    char str[strlen(input)];
    char *temp;
    strcpy(str, input);
    temp = strtok(str, "|");
    while(temp != NULL){
        commands[i] = new char[strlen(temp)];
        strcpy(commands[i], temp);
        i++;
        temp = strtok(NULL, "|");
    }
    if(i == 1){
        return 0;
    }
    return i;
}

// seperate a command into words. Returns an array with a word in each index
int parseSpace(char *input, char **words){
    int i = 0;
    char str[strlen(input)]; //copy string otherwise input will be modifies also in main, due to the value it takes inside strtok
    strcpy(str, input);
    char *temp = strtok(str, " ");
    while(temp != NULL){
        words[i] = new char[strlen(temp)];
        strcpy(words[i], temp);
        i++;
        temp = strtok(NULL, " ");
    }
    words[i] = NULL;
    return i;
}


//check whether the command has ampersand and remove it 
int isAmpersand(char **commands, int words){
    for(int i =0; i < words; i++){
        if(commands[i][0] == '&'){
            commands[i] = NULL;
            return 1;
        }else if(commands[i][strlen(commands[i])-1] == '&'){
            commands[i][strlen(commands[i])-1] = '\0';
            return 1;
        }
    }
    return 0;
}

