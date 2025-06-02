#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "woordle.h"

// We want to check if the two selected words are disjoint.
bool disjoint(const char *a, const char *b, int k) {
    bool used[26] = {false};
    for (int i = 0; i < k; i++) used[a[i] - 'a'] = true;
    for (int i = 0; i < k; i++) if (used[b[i] - 'a']) return false;
    return true;
}

// We start by implementing the generateDict function.
Trie *generateDict(const char *filename, int k, char *selected1, char *selected2) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return NULL; // open the file and check if it exists

    Trie *dict = create(); // create the trie
    int count = 0, capacity = 16;
    char **words_arr = malloc(capacity * sizeof(char *));
    if (!words_arr) {
        fclose(fp);
        return NULL;
    }

    char word_arr[128]; // temporary buffer for each word
    while (fgets(word_arr, sizeof(word_arr), fp)) {
        char *newline = strchr(word_arr, '\n'); // remove newline
        if (newline) *newline = '\0';
        if ((int)strlen(word_arr) != k) continue; // skip if word is not of length k

        insert(dict, word_arr); // insert into Trie

        if (count >= capacity) {
            char **tmp = realloc(words_arr, 2 * capacity * sizeof(char *));
            if (!tmp) {
                fclose(fp);
                return NULL;
            }
            words_arr = tmp;
            capacity *= 2;
        }

        words_arr[count++] = strdup(word_arr); // copy word into array
    }

    fclose(fp);

    if (count == 0) {
        free(words_arr);
        return dict;
    }

    int a = drand48() * count; // pick a random word
    if (selected1) strncpy(selected1, words_arr[a], k + 1);

    // Pick second word which is disjoint
    if (selected2) {
        int tries = 1000;
        while (tries--) {
            int b = drand48() * count;
            if (disjoint(selected1, words_arr[b], k)) {
                strncpy(selected2, words_arr[b], k + 1);
                break;
            }
        }
    }

    for (int i = 0; i < count; i++) free(words_arr[i]);
    free(words_arr);

    return dict;
}

// We now move to the second subtask i.e guess function.
char *guess(Trie *dict, int k) {
    char word_arr[128]; // input buffer
    printf("What is your guess?: ");
    while (true) {
        if (!fgets(word_arr, sizeof(word_arr), stdin)) continue;
        char *newline = strchr(word_arr, '\n');
        if (newline) *newline = '\0';

        for (int i = 0; word_arr[i]; i++) word_arr[i] = tolower(word_arr[i]);

        if ((int)strlen(word_arr) != k) {
            printf("Invalid word. Try again: ");
            continue;
        }

        bool valid = true;
        for (int i = 0; i < k; i++) {
            if (!isalpha(word_arr[i])) valid = false;
        }

        if (!valid) {
            printf("Invalid word. Try again: ");
            continue;
        }

        if (!dict || lookup(dict, word_arr)) break;
        else printf("Invalid word. Try again: ");
    }

    char *copy = malloc(strlen(word_arr) + 1);
    strcpy(copy, word_arr);
    return copy;
}

// Compare guess with actual words and generate feedback.
feedback_result *getFeedback(const char *g, const char *w1, const char *w2, int k) {
    feedback_result *res = malloc(sizeof(feedback_result) * k);
    if (!res) return NULL;

    bool marked1[32] = {0}, marked2[32] = {0};

    for (int i = 0; i < k; i++) {
        if (w2 && g[i] == w1[i] && g[i] == w2[i])
            res[i] = QCORRECT;
        else if (g[i] == w1[i])
            res[i] = CORRECT, marked1[i] = true;
        else if (w2 && g[i] == w2[i])
            res[i] = QCORRECT, marked2[i] = true;
        else
            res[i] = WRONG;
    }

    for (int i = 0; i < k; i++) {
        if (res[i] != WRONG) continue;
        for (int j = 0; j < k; j++) {
            if (!marked1[j] && g[i] == w1[j]) {
                res[i] = (w2) ? QWRONGPOS : WRONGPOS;
                marked1[j] = true;
                break;
            }
        }

        if (res[i] == WRONG && w2) {
            for (int j = 0; j < k; j++) {
                if (!marked2[j] && g[i] == w2[j]) {
                    res[i] = QWRONGPOS;
                    marked2[j] = true;
                    break;
                }
            }
        }
    }

    return res;
}

// Print the feedback using emoji blocks.
void printFeedback(const feedback_result *f, int k) {
    printf("Result: ");
    for (int i = 0; i < k; i++) {
        switch (f[i]) {
            case CORRECT:     printf("🟩"); break;
            case WRONGPOS:    printf("🟨"); break;
            case WRONG:       printf("⬛"); break;
            case QCORRECT:    printf("🟢"); break;
            case QWRONGPOS:   printf("🟡"); break;
        }
    }
    printf("\n");
}

// Check if the player has won (all letters are correct)
bool checkWin(const feedback_result *f, int k) {
    for (int i = 0; i < k; i++) {
        if (f[i] != CORRECT && f[i] != QCORRECT) return false;
    }
    return true;
}

