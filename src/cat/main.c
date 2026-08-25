#include <stdio.h>
#include <string.h>

#include "errorHundler.h"
#include "operFunctions.h"

void cat_oper_mode(char opOrAr[], FILE *path, int *i, int *bflag) {
  char str[1000] = "";
  char *rstr = fgets(str, sizeof(str), path);

  while (rstr != NULL) {
    if (strcmp(opOrAr, "") == 0 && path == stdin) printf("%s", str);

    if (strcmp(opOrAr, "") == 0 && path != stdin) {
      do {
        printf("%s", str);
      } while (fgets(str, sizeof(str), path) != NULL);
    }

    if (strcmp(opOrAr, "-b") == 0 || strcmp(opOrAr, "--number-nonblank") == 0)
      b_oper(str, i, bflag);
    if (strcmp(opOrAr, "-e") == 0 || strcmp(opOrAr, "-E") == 0) e_oper(str);
    if (strcmp(opOrAr, "-n") == 0 || strcmp(opOrAr, "--number") == 0)
      n_oper(str, i, bflag);
    if (strcmp(opOrAr, "-s") == 0 || strcmp(opOrAr, "--squeeze-blank") == 0)
      s_oper(str, i);
    if (strcmp(opOrAr, "-t") == 0 || strcmp(opOrAr, "-T") == 0) t_oper(str);

    rstr = fgets(str, sizeof(str), path);
  }
}

void files_type(int argc, char *argv[], int oper, int *k, int *bflag) {
  FILE *file;
  for (int i = oper; i < argc; i++) {
    file = fopen(argv[i], "r");
    if (file != NULL) {
      (oper == 1) ? cat_oper_mode("", file, k, bflag)
                  : cat_oper_mode(argv[1], file, k, bflag);
      fclose(file);
    } else
      fprintf(stderr, "cat: %s: No such file or directory\n", argv[i]);
  }
}

void logic(int argc, char *argv[]) {
  int i = 1;
  int bflag = 1;
  if (argc == 1) cat_oper_mode("", stdin, &i, &bflag);

  if (argc == 2 && argv[1][0] == '-') cat_oper_mode(argv[1], stdin, &i, &bflag);

  if (argc > 1 && argv[1][0] != '-') files_type(argc, argv, 1, &i, &bflag);

  if (argc > 2 && argv[1][0] == '-') files_type(argc, argv, 2, &i, &bflag);
}

int main(int argc, char *argv[]) {
  if (!error_handler(
          argc, argv,
          "^(--number-nonblank|--number|--squeeze-blank|-[beEnstT])$")) {
    logic(argc, argv);
  }
  return 0;
}
