#include <iostream>
#include <vector>
#include <cstring> 
#include <fcntl.h> // open, close
#include <sys/stat.h> // for mode_t
#include <unistd.h> //for dup2, close
#include <glob.h> // for glob()
#include "./includes/parse.h"
#include "./includes/main.h"
#include "./includes/execute.h"
#include "./includes/alias.h"

using namespace std;



int main(void){
    char *commands[MAXWORDS];
    char *argv[MAXWORDS];
    int words;
    int seq;
    int special = 0;
    list<char *> history ;
    map<string, char*> alias; 
    
    while(1){
        cout << "in-mysh-now:> " ;
        int bg = 0;
        char str[MAXCHARS];
        cin.getline(str, MAXCHARS);

        if(specialCommands(str, history, alias)){
            continue;
        }
        int pipe = parsePipe(str, commands);

        if(pipe == 0){
            freeSpace(commands, pipe); //no more use of pipe utility. There is only 1 command
            replaceAlias(alias, str);
            seq = parseSeq(str, commands);
            for(int i =0; i < seq; i++){
                words = parseSpace(commands[i], argv);
                bg = isAmpersand(argv, words);
                execute(argv, bg);
            }
            freeSpace(commands, seq);
        }else{
            for(int i =0; i < pipe; i++){
                replaceAlias(alias, commands[i]);
            }
            execPipe(commands, pipe);
            freeSpace(commands, pipe);
        }
    }

    //delete the allacated memory of each command from the list
    std::list<char*>::iterator it ;
    for(it = history.begin(); it != history.end(); it++){
        delete (*it);
    }

    return 0;
}


int specialCommands(char* str, std::list<char*>& history, map<string, char*>& alias){
    char *words[MAXWORDS];
    int w;
    char *temp;

    if(strlen(str) == 0){
        return 1; //skipping empty inputs
    }

    // history section 
    if(history.size() == 20){
        temp = history.front();
        delete(temp);
        history.pop_front();
    }
    temp = new char[strlen(str)];
    strcpy(temp, str);
    history.push_back(temp);


    // special words section
    w = parseSpace(str, words);
    if(strcmp(words[0], "exit") == 0){
        freeSpace(words, w);
        exit(0);
    }else if(strcmp(words[0], "cd") == 0){
        chdir(words[1]);
        freeSpace(words, w);
        return 1;
    }else if(strcmp(words[0], "h") == 0){
        //rerun the command
        if(words[1] != NULL){
            int num = atoi(words[1]);
            temp = getItem(history, num);
            strcpy(str, temp);
            return 0;
        }
        //delete "history" from history
        temp = history.back();
        delete(temp);
        history.pop_back();

        //iterate the list
        std::list<char*>::iterator it ;
        int i;
        for(it = history.begin(), i = 0; it != history.end(); it++, i++){
            cout << i <<") " << *it << endl;
        }
        
        return 1;
    }else if(strcmp(words[0], "alias") == 0){
        createAlias(str, alias);
        return 1;
    }
    freeSpace(words, w);
    return 0;
}

// freeing dynamically allocated space
void freeSpace(char** array, int width){
    for(int i = 0; i < width; i++){
        delete array[i];
    }
}

// make any redirections and return the coomand without the extra chars
void stdredirection(char** argv, char** returnv){
    int i = 0;
    int k = 0;
    int fdin, fdout;
    mode_t fdmode = S_IRUSR|S_IWUSR|S_IRGRP| S_IROTH;
    while(argv[i] != NULL){
        switch(argv[i][0]){
            case '>':
            {
                mode_t flags = O_WRONLY|O_TRUNC|O_CREAT; // set flags with a default value
                if(argv[i][1] == '>'){
                    flags = O_WRONLY | O_APPEND ;
                }
                i++; // go to next word, must be the file name
                if ((fdout = open(argv[i], flags, fdmode)) == -1){
                    perror("Opening file error");
                    exit(1);
                }
                close(1);
                dup2(fdout, STDOUT_FILENO);
                i++; //skip filename from arguments
                break;
            }
            case '<':
                i++;
                if ((fdin = open(argv[i], O_RDONLY, fdmode)) == -1){
                    perror("Opening file");
                    exit(1);
                }
                close(0);
                dup2(fdin, STDIN_FILENO);
                i++; //skip filename from arguments
                break;
            default:
                returnv[k++] = argv[i++];
                break;
        }
    }
    returnv[k] = NULL;
}

void wildChars(char** commands, char** argv){
    glob_t gstruct;
    char **found;
    int r;
    int k = 0;
    int i = 0; // skip commands[0] cause its the command name 
    while (commands[i] != NULL){
        r = glob(commands[i], GLOB_ERR, NULL, &gstruct);
        if( r==GLOB_NOMATCH ){ // glob didnt find match case 
            argv[k++] = commands[i++]; //increase k, i here 
            continue; // and skip the rest...
        }
        found = gstruct.gl_pathv;
        int index = 0;
        while(found[index] != NULL){
            argv[k++] = found[index++];
        }
        i++;
    }
    argv[k] = NULL;
}

char* getItem(list<char*> list, int num){
    std::list<char*>::iterator it ;
    int i;
    for(it = list.begin(), i = 0; it != list.end() && i < num; it++, i++);
    return *it;
}

