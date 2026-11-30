#include <stdio.h>
#define MAXLINE 1000    /* maximum input line size */

int getlinec(char line[], int maxline);
void copy(char to[], char from[]);

/* print the longest input line */
int main()
{
    int len;    /* current line length */
    int max;    /* maximum length seen so far */
    char line[MAXLINE]; /* current input line */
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

/* getlinec: return the length of each line. An EOF returns 0 */
int getlinec(char s[], int lim) {
    int c, i, j;

    c = 0;
    j = 0; 

    for (i = 0; (c = getchar()) != EOF && c != '\n'; i++)
        // i can exceed lim so we need another variable j to index the array
        // Need to increment j because the loop only increment i
        // j < lim - 2 because it needs to account for the newline and EOF OR one more char and EOF
        if (j < lim - 2) {
            s[j] = c;
            ++j;
        }
    /* Non EOF character to be added next-to-last */
    if (c == '\n') {
        s[j] = c;
        ++j;
        ++i;
    }
    s[j] = '\0';

    return i;
}

/* copy: copy an array of characters */
void copy(char to[], char from[]) {
    for (int i = 0; (to[i] = from[i]) != '\0'; i++);
}
