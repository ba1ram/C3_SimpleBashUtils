#include <stdio.h>
#include <string.h>

#include "options.h"
#include "parser.h"

void logic(ParsingData* arguments) {
  if (arguments->file_count > 0) {
    for (int i = 0; i < arguments->file_count; i++) {
      FILE* file = fcreate(arguments->files[i], arguments->s);
      if (file != NULL) {
        splitByOper(file, arguments, i);

        fclose(file);
      }
    }

  } else {
    arguments->f = 0;
  }
}

void print(ParsingData arguments);

int main(int argc, char* argv[]) {
  ParsingData arguments = {0};

  parsing(argc, argv, &arguments);

  logic(&arguments);

  destroy_parsing(&arguments);

  return 0;
}