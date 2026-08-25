#include "errorHundler.h"

int error_handler(int argc, char *argv[], char pattern[]) {
  int reti = 0;
  if (argc > 1 && argv[1][0] == '-') {
    regex_t regex;

    reti = regcomp(&regex, pattern, REG_EXTENDED);
    if (reti) {
      printf("Not compile regex\n");
      return 0;
    }

    reti = regexec(&regex, argv[1], 0, NULL, 0);

    if (reti) {
      printf("cat: invalid option -- '%s'\n", argv[1]);
    }

    regfree(&regex);
  } else
    reti = 0;

  return reti;
}