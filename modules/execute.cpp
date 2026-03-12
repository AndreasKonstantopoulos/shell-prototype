#include <iostream>
#include <sys/wait.h> //for wait() and its flags
#include <unistd.h> // for pipes()
#include "../includes/parse.h"
#include "../includes/main.h"
#include "../includes/execute.h"

using namespace std;

void execPipe(char **commands, int num){ // num is the number of commands seperated by pipes
    int p[2 * (num-1)];
    int pid;
    int status;
    char *argv[MAXWORDS];
    char *withoutSeq[MAXWORDS];
    int words;
    int seq;

    for(int i = 0; i < num-1; i++){ //In 3 commands we need 2 pair of pipes
        if(pipe(p+(i*2)) == -1){
            perror("Pipe call");
            exit(1);
        }
    }

    for(int i = 0; i < num; i++){
        seq = parseSeq(commands[i], withoutSeq);
        for(int k = 0; k < seq; k++){
            if((pid = fork()) == -1){
                perror("Fork error!!!");
                exit(-1);
            }else if(pid == 0){ // inside child
                words = parseSpace(withoutSeq[k], argv);
                if(i != num-1){ //if not last, redirect output to next process
                    dup2(p[2*i+1], 1);
                }else{ //if last check for redirections to files
                    stdredirection(argv, argv);
                    // parseArgv(argv, argv);
                }

                if(i != 0){ //if not first command, redirect input from previous process
                    dup2(p[2*(i-1)],0);
                }

                for(int j = 0; j < 2*(num-1); j++){
                    close(p[j]);
                }

                execvp(argv[0], argv);
            }
        }
    }
    for(int j = 0; j < 2*(num-1); j++){
        close(p[j]);
    }
    for(int i= 0; i < num; i++){
        wait(&status);
    }
}


void execute(char **argv, int mode){
    pid_t kidpid = fork();
    char *temp[MAXCHARS];
    signal(SIGCHLD, sigchld_handler); 

    if(kidpid < 0){
        perror("Fork error!!!");
        exit(-1);

    }else if(kidpid == 0){ // inside child
        stdredirection(argv, argv); // we can use the same var because because output var is the inserted car without some chars
        wildChars(argv, temp); // meanwhile, here we need new var because returned var is the one we inserted plus some more words 
        execvp(temp[0], temp);
        perror("Command not found\n");
        exit(-1);
    }else{ // in parent 
        if(mode == 0){
            int pid = wait(NULL);
        }
    }
}


void sigchld_handler(int sig){
    while(waitpid(-1, NULL, WNOHANG) > 0);
}