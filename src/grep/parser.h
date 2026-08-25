#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define ParsingData struct ProcessData

struct ProcessData {
  int e;
  int i;
  int v;
  int c;
  int l;
  int n;
  int h;
  int s;
  int f;
  int o;

  char** template;
  int temp_count;
  char** files;
  int file_count;
};

void parsing(int argc, char* argv[], ParsingData* arguments);
void destroy_parsing(ParsingData* arguments);

#endif
