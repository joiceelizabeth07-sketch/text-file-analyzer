
#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Stats {
    long chars;
    long words;
    long lines;
};

int analyze(const char *name, struct Stats *s)
{
    FILE *fp;
    int ch, last = '\n', inWord = 0;

    fp = fopen(name, "r");

    if (fp == NULL)
        return 0;

    s->chars = 0;
    s->words = 0;
    s->lines = 0;

    while ((ch = fgetc(fp)) != EOF) {
        s->chars++;

        if (ch == '\n')
            s->lines++;

        if (isspace((unsigned char)ch)) {
            inWord = 0;
        }
        else if (!inWord) {
            inWord = 1;
            s->words++;
        }

        last = ch;
    }

    if (last != '\n' && s->chars > 0)
        s->lines++;

    fclose(fp);
    return 1;
}

int main(void)
{
    char name[100];
    struct Stats s;

    printf("Enter file name: ");

    if (fgets(name, sizeof(name), stdin) == NULL)
        return 1;

    name[strcspn(name, "\n")] = '\0';

    if (!analyze(name, &s)) {
        printf("Error: cannot open %s\n", name);
        return 1;
    }

    printf("Characters: %ld\n", s.chars);
    printf("Words     : %ld\n", s.words);
    printf("Lines     : %ld\n", s.lines);

    return 0;
}
