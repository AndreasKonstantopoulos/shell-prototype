// Given a char* array, assign in every position of commands the 
// commands seperated by | and returns the total number of them
int parsePipe(char* str, char** commands);

// Given a char* array, assign in every array position the 
// words seperated by space and returns the total number of them
int parseSpace(char* str, char** words);

// Given a char* array, assign in every array position the 
// commands seperated by ; and returns the total number of them
// If doesnt exist returns 1
int parseSeq(char* str, char** commands);

// Given an array of commands, checks whether exist an ampersand 
// char alone or whether exists in the end of a word.
int isAmpersand(char** commands, int words);