#include <map>

// Creates alias and prints it. If there is already an alias with 
// the same key word returns a message. 
void createAlias(char* str, std::map<std::string, char*>& alias);

// Given a string with the command, finds alias' keywords and 
// replace them with its real command. Returns 1 if executes a 
// replacement or 0 if not
int replaceAlias(std::map<std::string,char*> alias, char* command);

// Given an array of char*, compose them to a single array.
void composeCommand(char** commands, char* argv);