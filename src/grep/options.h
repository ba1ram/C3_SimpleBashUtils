#ifndef OPTIONS
#define OPTIONS

#include <ctype.h>
#include <string.h>

#include "parser.h"

FILE* fcreate(char* parentName, int invisible);
int inputLogic(char* str, ParsingData arguments);
void o_option(char* str, ParsingData arguments, char* fileName, int lineNumber);
void f_option(ParsingData* arguments, FILE* tmpFile);
void splitByOper(FILE* file, ParsingData* arguments, int i);

#endif