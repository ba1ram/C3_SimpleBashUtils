#include "options.h"

FILE* fcreate(char* parentName, int invisible) {
  FILE* parent = fopen(parentName, "r");
  if (parent == NULL && !invisible) {
    fprintf(stderr, "grep: %s: No such file or directory\n", parentName);
  }
  return parent;
}

int strnicasestr(const char* haystack, const char* needle) {
  while (*haystack) {
    const char* h = haystack;
    const char* n = needle;

    while (*n && (tolower((unsigned char)*h) == tolower((unsigned char)*n))) {
      h++;
      n++;
    }

    if (*n == '\0') {
      return 1;  // Совпадение найдено
    }

    haystack++;
  }
  return 0;  // Совпадения нет
}

int inputLogic(char* str, ParsingData arguments) {
  int rezult = 0;
  for (int i = 0; i < arguments.temp_count; i++) {
    char* temp = arguments.template[i];
    if ((arguments.i && arguments.v && !strnicasestr(str, temp)) ||
        (arguments.i && !arguments.v && strnicasestr(str, temp)) ||
        (!arguments.i && arguments.v && !strstr(str, temp)) ||
        (!arguments.i && !arguments.v && strstr(str, temp))) {
      rezult = 1;
      break;
    }
  }
  return rezult;
}

void o_option(char* str, ParsingData arguments, char* fileName,
              int lineNumber) {
  int strLen = strlen(str);
  int flag = 1;
  char retStr[1000];

  int count = 0;
  for (int i = 0; i < strLen && !arguments.v; i++) {
    for (int j = 0; j < arguments.temp_count; j++) {
      flag = 1;
      int tempLen = strlen(arguments.template[j]);
      if (tempLen < (strLen - i)) {
        for (int k = 0; k < tempLen; k++) {
          if ((arguments.i &&
               tolower(arguments.template[j][k]) != tolower(str[i + k])) ||
              (!arguments.i && arguments.template[j][k] != str[i + k])) {
            flag = 0;
            break;
          }
        }
        if (flag) {
          count++;
          if (arguments.file_count > 1 && count > 1) printf("%s:", fileName);
          if (arguments.n && count > 1) printf("%d:", lineNumber);
          int q = 0;
          for (int k = i; k < tempLen + i; k++) {
            printf("%c", str[k]);
            retStr[q] = str[k];
            q++;
          }
          printf("\n");
        }
      }
    }
  }
}

void f_option(ParsingData* arguments, FILE* tmpFile) {
  char str[1000];
  int strCount = 0;
  while (fgets(str, sizeof(str), tmpFile) != NULL) strCount++;
  fseek(tmpFile, 0, SEEK_SET);

  arguments->temp_count = strCount;
  arguments->template = malloc(strCount * sizeof(char*));
  for (int i = 0; i < strCount; i++) {
    fgets(str, sizeof(str), tmpFile);
    arguments->template[i] = malloc((strlen(str) + 1) * sizeof(char));
    strcpy(arguments->template[i], str);
  }
}

void splitByOper(FILE* file, ParsingData* arguments, int i) {
  int lineNumber = 0;
  int foundSize = 0;
  char str[1000];
  if (arguments->f) {
    FILE* tmpFile = fcreate(arguments->template[0], arguments -> s);
    arguments->temp_count = 0;
    if (tmpFile != NULL)
      f_option(arguments, tmpFile);
    else
      return;
    fclose(tmpFile);
  }
  while (fgets(str, sizeof(str), file) != NULL) {
    lineNumber++;
    if (inputLogic(str, *arguments)) {
      foundSize++;

      if (arguments->l) {
        printf("%s\n", arguments->files[i]);
        break;
      }

      if (!arguments->h && arguments->file_count > 1 &&
          arguments->c == foundSize)
        printf("%s:", arguments->files[i]);
      if (!arguments->h && arguments->file_count > 1 && !arguments->c)
        printf("%s:", arguments->files[i]);
      if (arguments->n && !arguments->c) printf("%d:", lineNumber);
      if (arguments->o && !arguments->c) {
        o_option(str, *arguments, arguments->files[i], lineNumber);
      } else if (!arguments->c)
        printf("%s", str);
      if (!strstr(str, "\n") && !arguments->o && !arguments->c) printf("\n");
    }
  }
  if (arguments->c && !arguments->l && foundSize == 0 &&
      arguments->file_count > 1)
    printf("%s:%d\n", arguments->files[i], foundSize);
  else if (arguments->c && !arguments->l)
    printf("%d\n", foundSize);
}
