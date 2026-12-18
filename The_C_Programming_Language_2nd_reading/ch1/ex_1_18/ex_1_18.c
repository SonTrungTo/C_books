/**
 * Write a program to remove trailing blanks and tabs from each line of input,
 * and to delete entirely blank lines
 * */
#include "../common/utils.h"

#define MAXLINE    1000 /* maximum input line size */
#define MIN_LENGTH 0    /* minimum length of line to print */

int main()
{
    char line[MAXLINE]; /* current input line */

    while (printlines_trimmed(line, MAXLINE, MIN_LENGTH) > 0)
        ;
}
