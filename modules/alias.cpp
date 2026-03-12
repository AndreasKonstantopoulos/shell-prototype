#include <map>
#include <iostream>
#include <cstring>
#include "../includes/alias.h"
#include "../includes/main.h"
#include "../includes/parse.h"

using namespace std;

void createAlias(char* str, map<string, char*>& alias){
    char* words[MAXWORDS];
    int w = parseSpace(str, words);
    if(w < 3){
        perror("More arguments needed!!!");
        exit(1);
    }
    string temp;
    temp = words[1];
    if(alias[temp] != NULL){
        cout << "This alias keyword is used" << endl;
        return ;
    }
    alias[temp] = new char[strlen(words[2])];
    strcpy(alias[temp], words[2]);
    cout << words[1] << " = " << alias[temp] << endl; // DEBUGGING
    freeSpace(words, w);
}

int replaceAlias(map<string, char*> alias, char* command){
    char *words[MAXWORDS];
    int w = parseSpace(command, words);
    string temp;
    int rval = 0;
    for(int i =0; i < w; i++){
        temp = words[i];
        if(alias[temp] != NULL){
            delete(words[i]);
            words[i] = new char[strlen(alias[temp])]; //words[i] now needs more space
            strcpy(words[i], alias[temp]);
            rval = 1;
        }
    }
    composeCommand(words, command);
    freeSpace(words, w);
    return rval;
}


void composeCommand(char** commands, char* argv){
    int i =0; 
    while(commands[i] != NULL){
        if(i == 0){
            strcpy(argv, commands[i]);
        }else{
            strcat(argv, commands[i]);
        }
        strcat(argv, " ");
        i++;
    }
}