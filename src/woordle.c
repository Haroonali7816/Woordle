#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>

// We start by redefining the Trie data structure as we did in the diction.h
typedef struct TrieNode Trie;
// Then we declare the  functions again.
Trie *create(void);
void insert(Trie *root, const char *word);
bool lookup(Trie *root, const char *word);
void destroy(Trie *root);

// Feedback results (including quantum version)
typedef enum {
    CORRECT,
    WRONGPOS,
    WRONG,
    QCORRECT,
    QWRONGPOS
} feedback_result;

// We then declare the functions that are to be used in woordle.c as told in the instructions.
Trie *generateDict(const char *filename, int k, char *selected1, char *selected2);
char *guess(Trie *dict, int k);
feedback_result *getFeedback(const char *guess, const char *word1, const char *word2, int k);
void printFeedback(const feedback_result *f, int k);
bool checkWin(const feedback_result *f, int k);

// The implementation for the quantum part. We want to check if the two words we get are disjoint.
bool disjoint(const char *a, const char *b, int k) {
    bool used[26] = {false};
    for (int i = 0; i < k; i++) used[a[i] - 'a'] = true;
    for (int i = 0; i < k; i++) if (used[b[i] - 'a']) return false;
    return true;
}

// We start by implementing the generateDict function.
Trie *generateDict(const char *filename, int k, char *selected1, char *selected2) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return NULL;

    Trie *dict = create();
    int count = 0, capacity = 16;
    char **words = malloc(capacity * sizeof(char *));
    if (!words) {
        fclose(fp);
        return NULL;
    }

    char buffer[128];
    while (fgets(buffer, sizeof(buffer), fp)) {
        char *newline = strchr(buffer, '\n');
        if (newline) *newline = '\0';
        if ((int)strlen(buffer) != k) continue;

        insert(dict, buffer);

        if (count >= capacity) {
            char **tmp = realloc(words, 2 * capacity * sizeof(char *));
            if (!tmp) {
                for (int i = 0; i < count; i++) free(words[i]);
                free(words);
                fclose(fp);
                return NULL;
            }
            words = tmp;
            capacity *= 2;
        }

        words[count++] = strdup(buffer);
    }

    fclose(fp);

    if (count == 0) {
        free(words);
        return dict;
    }

    // Safely copy selected1 from words[]
    int a = drand48() * count;
    if (selected1) strncpy(selected1, words[a], k + 1);

    // Now select disjoint selected2 word
    if (selected2) {
        int tries = 1000;
        while (tries--) {
            int b = drand48() * count;
            if (disjoint(selected1, words[b], k)) {
                strncpy(selected2, words[b], k + 1);
                break;
            }
        }
    }

    // Cleanup
    for (int i = 0; i < count; i++) free(words[i]);
    free(words);

    return dict;
}


// We now move to the second subtask i.e woordle.c.
char *guess(Trie *dict, int k) {
    char input[128];
    printf("What is your guess?: ");
    while (true) {
        if (!fgets(input, sizeof(input), stdin)) continue;
        char *newline = strchr(input, '\n');
        if (newline) *newline = '\0';

        for (int i = 0; input[i]; i++) input[i] = tolower(input[i]);
        if ((int)strlen(input) != k) {
            printf("Invalid word. Try again: ");
            continue;
        }

        bool valid = true;
        for (int i = 0; i < k; i++) {
            if (!isalpha(input[i])) valid = false;
        }

        if (!valid) {
            printf("Invalid word. Try again: ");
            continue;
        }

        if (!dict || lookup(dict, input)) break;
        else printf("Invalid word. Try again: ");
    }

    char *copy = malloc(strlen(input) + 1);
    strcpy(copy, input);
    return copy;
}


// We now compare the user's guess with the correct words and generate feedback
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

// Now we print feedback in emoji symbols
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

// Check if the user has guessed all letters correctly
bool checkWin(const feedback_result *f, int k) {
    for (int i = 0; i < k; i++) {
        if (f[i] != CORRECT && f[i] != QCORRECT) return false;
    }
    return true;
}

