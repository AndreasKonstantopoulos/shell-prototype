#include <list>
#include <map>

#define MAXWORDS 50
#define MAXCHARS 150


// Given an array of char*, finds special chars '>, < , >>', opens the 
// specified file, duplicate the stream to standard i/o and gives to 
// returnv array the words from argv except from the special chars and
// the filename.
void stdredirection(char** argv, char** returnv);

// Given a command checks whether exists some special words such as "exit
// cd, history, alias" that have a diffrent way of execution. Returns 0
// when no other actions needed or when is executed an ex-command which 
// is copied to str and 1 when is needed a diffrent action.
int specialCommands(char *str, std::list<char*>&, std::map<std::string, char*>&);

// Given an array of pointers, frees all the dynamically created space
// stores to it 
void freeSpace(char** array, int width);

// Given an array with char* checks whether exists a word with wild 
// character and replace it with all possible files. argv contains all 
// words that existed in commands plus those of wild chars, all of 
// them in seperate indexes
void wildChars(char** commands, char** argv);

// Returns the item stored in the numth place 
char* getItem(std::list<char*> list, int num);