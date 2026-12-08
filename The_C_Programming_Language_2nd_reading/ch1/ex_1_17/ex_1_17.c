/* Print lines longer than 80 characters */
#include "../common/utils.h"

#include <stdio.h>

#define MAXLINE 1000  /* maximum input line size */
#define MIN_LENGTH 81 /* minimum length of line to print */

int main() {
    char line[MAXLINE];     /* current input line */

    while (printlines(line, MAXLINE, MIN_LENGTH) > 0)
        ;

}
