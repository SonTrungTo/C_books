#include <stdio.h>
#define MAXLINE 3000    /* maximum input line size, need to be flexible */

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
    int c, i;

    c = 0; // c must be init first

    for (i = 0; i < lim - 1 && (c = getchar()) != EOF && c != '\n'; i++)
        s[i] = c;
    /* Newline character to be added next-to-last */
    if (c == '\n') {
        s[i] = c;
        ++i;
    }
    s[i] = '\0';

    return i;
}

/* copy: copy an array of characters */
void copy(char to[], char from[]) {
    for (int i = 0; (to[i] = from[i]) != '\0'; i++);
}
