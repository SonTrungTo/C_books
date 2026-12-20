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

/* printlines: print lines that are at least min_length characters long */
int printlines(char s[], int lim, int min_length) {
    int c, i, j, p;

    c = 0;
    j = 0;
    p = 0;

    for (i = 0; (c = getchar()) != EOF && c != '\n'; i++)
        // i can exceed lim so we need another variable j to index the array
        // Need to increment j because the loop only increment i
        // j < lim - 1 keeps the last slot free for '\0'
        if (j < lim - 1) {
            s[j] = c;
            ++j;
        } else {
        /* If the buffer is too small,
        ** print the whole line and putchar the rest until it ends
        ** there are 2 edge cases: j = lim - 1 and the next character is a newline
        ** and ONLY the next character is a newline.
        **/
            if (p == 0) {
                s[j] = '\0';
                printf("%s", s);
                p = 1;
            }
            putchar(c);
        }
    /* The newline always counts in the length; store it only if it fits
    ** otherwise it will miss the newline as it needs to store the null '\0' character
    **/
    if (c == '\n') {
        if (j < lim - 1) {
            s[j] = c;
            ++j;
        }
        // This is to print the newline if the buffer was too small,
        // exceeds the limit (the latter case above).
        if (p == 1) putchar(c);
        ++i;
    }
    s[j] = '\0';

    /** Print the line:
    *** - if the line ends with a newline, discount it from the total as
    *** it doesn't count towards the character length
    *** - if the line doesn't end with a newline, count it towards the total
    *** character length
    **/
    if (p == 0 && (
        (c == '\n' && i - 1 >= min_length) ||
        (c != '\n' && i >= min_length)
    )) {
        printf("%s", s);
        /* Print the newline if the buffer was too small, stops at the limit
        ** (the former case above happened).
        **/
        if (c == '\n' && j == (lim - 1)) putchar(c);
    }

    return i;
}

/* printlines_trimmed: print lines that are at least min_length characters long
 * after trimming trailing blanks and tabs
 * */
int printlines_trimmed(char s[], int lim, int min_length) {
    int c, i, j, p;

    c = 0;
    j = 0;
    p = 0;

    for (i = 0; (c = getchar()) != EOF && c != '\n'; i++)
        if (j < lim - 1) {
            s[j] = c;
            ++j;
        } else {
            if (p == 0) {
                s[j] = '\0';
                trimlines(s, lim);
                printf("%s", s);
                p = 1;
            }
            putchar(c);
        }
    
    if (c == '\n') {
        if (j < lim - 1) {
            s[j] = c;
            ++j;
        }
        // This is to print the newline if the buffer was too small,
        // exceeds the limit (the latter case above).
        if (p == 1) putchar(c);
        ++i;
    }
    s[j] = '\0';

    /** Print the line:
    *** - if the line ends with a newline, discount it from the total as
    *** it doesn't count towards the character length
    *** - if the line doesn't end with a newline, count it towards the total
    *** character length
    **/
    if (p == 0 && (
        (c == '\n' && i - 1 >= min_length) ||
        (c != '\n' && i >= min_length)
    )) {
        trimlines(s, lim);
        printf("%s", s);
        /* Print the newline if the buffer was too small, stops at the limit
        ** (the former case above happened).
        **/
        if (c == '\n' && j == (lim - 1)) putchar(c);
    }

    return i;
}

/* trimlines: remove trailing blanks and tabs from each line */
/* need to fix! */
/* need to fix, Friday already! */
/* need to fix, Saturday night, watching movies... */
/* need to fix. Sunday night */
int trimlines(char s[], int lim) {
    int i, n;

    i = 0;
    n = 0;
    while (i < lim - 1 && s[i] != '\0') {
        i++;
    }
    if (s[i - 1] == '\n') n = 1;
    // printf("i: %d\n", i);
    /* Back up to the last non-blank character */
    while (i > 0 && (s[i - 1] == ' ' || s[i - 1] == '\t' || s[i - 1] == '\n')) {
        s[i - 1] = '\0';
        i--;
    }
    if (n == 1) {
        s[i] = '\n';
        s[i + 1] = '\0';
        i++;
    }

    // printf("i after: %d\n", i);
    // printf("%s", s);

    return i;
}
