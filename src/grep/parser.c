#include "parser.h"

void parsing(int argc, char* argv[], ParsingData* arguments) {
  int opt;
  arguments->template = malloc(argc * sizeof(char*));
  arguments->files = malloc(argc * sizeof(char*));

  while ((opt = getopt(argc, argv, "([ivclnhso])?(e:)?(f:)?")) != -1) {
    switch (opt) {
      case 'e':
        arguments->e = 1;
        arguments->template[arguments->temp_count] = optarg;
        arguments->temp_count++;
        break;
      case 'f':
        arguments->f = 1;
        arguments->template[arguments->temp_count] = optarg;
        arguments->temp_count++;
        break;
      case 'i':
        arguments->i = 1;
        break;
      case 'v':
        arguments->v = 1;
        break;
      case 'c':
        arguments->c = 1;
        break;
      case 'l':
        arguments->l = 1;
        break;
      case 'n':
        arguments->n = 1;
        break;
      case 'h':
        arguments->h = 1;
        break;
      case 's':
        arguments->s = 1;
        break;
      case 'o':
        arguments->o = 1;
        break;
      case '?':
        fprintf(stderr, "Parsing error\n");
        break;
    }
  }

  if (optind < argc && argv[optind][0] != '-' && arguments->temp_count == 0) {
    arguments->template[arguments->temp_count] = argv[optind++];
    arguments->temp_count++;
  }

  while (optind < argc) {
    arguments->files[arguments->file_count] = argv[optind++];
    arguments->file_count++;
  }
}

void destroy_parsing(ParsingData* arguments) {
  if (arguments->f)
    for (int i = 0; i < arguments->temp_count && arguments->template != NULL;
         i++) {
      if (arguments->template[i] != NULL) free(arguments->template[i]);
    }
  free(arguments->template);
  free(arguments->files);
}