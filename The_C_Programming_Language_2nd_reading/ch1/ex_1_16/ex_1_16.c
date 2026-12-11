#include "../common/utils.h"

#include <stdio.h>
#define MAXLINE 1000 /* maximum input line size */

/* print the longest input line */
int main()
{
    int len;               /* current line length */
    int max;               /* maximum length seen so far */
    char line[MAXLINE];    /* current input line */
    char longest[MAXLINE]; /* longest line saved here */

    max = 0;
    while ((len = getlinec(line, MAXLINE)) > 0)
        if (len > max) {
            max = len;
            copy(longest, line);
        }
    if (max > 0) {
        printf("%d", max);
        printf("\n");
        printf("%s", longest);
    }

    return 0;
}
