#include "operFunctions.h"

#include <stdio.h>
#include <string.h>

void b_oper(char str[], int *i, int *bflag) {
  if (strcmp(str, "\n") != 0 && *bflag) {
    printf("%6d\t", *i);
    (*i)++;
  }
  if (*bflag == 0) *bflag = 1;
  if (!strstr(str, "\n")) *bflag = 0;
  printf("%s", str);
}

void e_oper(char str[]) {
  size_t len = strlen(str);
  if (len > 0 && str[len - 1] == '\n' && strstr(str, "\n")) {
    str[len - 1] = '\0';
    strcat(str, "$");
    strcat(str, "\n");
  }

  printf("%s", str);
  fflush(stdout);
}

void n_oper(char str[], int *i, int *bflag) {
  if (*bflag) {
    printf("%6d\t", *i);
    (*i)++;
  }
  if (*bflag == 0) *bflag = 1;
  if (!strstr(str, "\n")) *bflag = 0;
  printf("%s", str);
}

void s_oper(char str[], int *sOut) {
  if (str[0] != '\n') {
    *sOut = 0;
    printf("%s", str);
  } else {
    if (*sOut == 0) {
      printf("%s", str);
    }
    *sOut = 1;
  }
}

void t_oper(char str[]) {
  char edStr[1000] = "";
  size_t i, j;
  for (i = 0, j = 0; i < strlen(str); (i)++) {
    if (str[i] == '\t') {
      edStr[j++] = '^';
      edStr[j++] = 'I';
    } else {
      edStr[j++] = str[i];
    }
  }
  printf("%s", edStr);
}
