#include <stdio.h>
#include "utils.h"

/* copy: copy an array of characters */
void copy(char to[], char from[]) {
    for (int i = 0; (to[i] = from[i]) != '\0'; i++);
}

/* getlinec: return the length of each line. An EOF returns 0 */
int getlinec(char s[], int lim) {
    int c, i, j;

    c = 0;
    j = 0; 

    for (i = 0; (c = getchar()) != EOF && c != '\n'; i++)
        // i can exceed lim so we need another variable j to index the array
        // Need to increment j because the loop only increment i
        // j < lim - 1 keeps the last slot free for '\0'
        if (j < lim - 1) {
            s[j] = c;
            ++j;
        }
    /* The newline always counts in the length; store it only if it fits */
    if (c == '\n') {
        if (j < lim - 1) {
            s[j] = c;
            ++j;
        }
        ++i;
    }
    s[j] = '\0';

    return i;
}
