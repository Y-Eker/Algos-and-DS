#include "word_index.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

WordEntry *load_word_index(FILE *input, int *word_count) {
    int a = fscanf(input, "%d", word_count);
    if (a != 1) return NULL;
    WordEntry *entries = malloc(*word_count * sizeof(WordEntry));
    char buf[31] = "";
    for (int i = 0; i < *word_count && fscanf(input, "%s", buf) == 1; i++) {
        char *string = malloc((strlen(buf) + 1) * sizeof(char));
        strcpy(string, buf);
        entries[i].word = string;
        entries[i].occurrences = 0;
    }
    return entries;
}

int find_word(const WordEntry word_entries[],
              int word_count,
              const char *word) {
    /* implement a case-insensitive search. */
    for (int i = 0; i < word_count; i++) {
        int is_same = 1;
        if (strlen(word) == strlen(word_entries[i].word)) {
            for (int j = 0; j < strlen(word); j++) {
                if (tolower(word[j]) != tolower(word_entries[i].word[j])) {
                    is_same = 0;
                    break;
                }
            }
        } else is_same = 0;
        if (is_same) return i;
    }
    return -1;
}

int count_words(FILE *input, WordEntry word_entries[], int word_count) {
    /* scan the text and update occurrence counters. */
    char buf[31];
    while (fscanf(input, "%s", buf) == 1) {
        int word_index = find_word(word_entries, word_count, buf);
        if (word_index != -1) {
            word_entries[word_index].occurrences += 1;
        }
    }
    return 1;
}

void destroy_word_index(WordEntry word_entries[], int word_count) {
    /* release every word and then the record array. */
    for (int i = 0; i < word_count; i++) {
        free(word_entries[i].word);
    }
    free(word_entries);
}
