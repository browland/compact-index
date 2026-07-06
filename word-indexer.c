#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "index.h"
#include <ctype.h>

char * fileName = "mobydick/pg2701.txt";
// init index
struct Index sindex;

// Simple key function
static int naiveHash(char *str) {
    int hash = 0;
    int i = 0;
    while(1) {
        int c = str[i];
        if(c == '\0') {
            printf("Hash of %s is %d\n", str, hash);
            return hash;
        }
        hash += c;
        i++;
    }
}

void handleWord(char *word, int len) {
    int key = naiveHash(word);
    insert(&sindex, key, word, len);
}

void handleLine(char *line, int len) {
    //printf("Line read: %s with size %d\n", line, len);

    char wordBuff[1000];
    int wordBuffPos = 0;
    for (int i=0; i<len; i++) {
        int c = line[i];
        //printf("Read char %c\n", c);
        // DISCARD CHARS
        // TODO should just be an else clause
        if (c == '.' || c == ',' || c == '_' || c == '(' || c == ')' || c == '[' || c == ']') {  // don't collect punctuation as part of words
            continue;
        }
        // WORD CHARS
        else if (c >= 'A' && c <= 'z') {
            c = tolower(c);
            //printf("Detected word char %c (wordBuff: %s)\n", c, wordBuff);
            wordBuff[wordBuffPos] = c;
            wordBuffPos++;
        // WHITESPACE
        } else if (c == '\n' || c == '\0' || c == ' ') {
            //printf("Detected whitespace (wordBuff: %s)\n", wordBuff);
            if (wordBuffPos == 0) {  // extra whitespace with no chars collected
                continue;
            }

            wordBuff[wordBuffPos] = '\0';    

            char *wordCopy = strdup(wordBuff);
            // TODO index it
            //printf("Extracted word %s\n", wordCopy);
            handleWord(wordCopy, strlen(wordCopy));

            wordBuffPos = 0;
        }
    }
}

int main() {
    FILE *file = NULL;
    char *line = NULL;
    size_t len = 0;
    ssize_t bytes_read = 0;

    file = fopen(fileName, "r");
    if (!file) {
        printf("ERROR could not open %s\n", fileName);
        return -1;
    }

    //printf("Opened OK: %s\n", fileName);


    init(&sindex, 1000);

    while ((bytes_read = getline(&line, &len, file)) != -1) {
        handleLine(line, bytes_read);
    }

    printIndex(&sindex);

    return 0;
}
