// Taking an array with char* elements, executes the command
// inside a child process. If mode = 1, is executed in the 
// background.
void execute(char** argv, int mode);

// Taking an array with array* elements, executes every command
// with the appropriate pipeline connection between every 
// command
void execPipe(char** commands, int num);

// Used in the top of the execute function, for taking the 
// child after terminating in the background mode
void sigchld_handler(int sig);