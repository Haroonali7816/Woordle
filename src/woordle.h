// woordle.h
#ifndef WOORDLE_H
#define WOORDLE_H

#include "diction.h"

// Feedback types
typedef enum {
    CORRECT,
    WRONGPOS,
    WRONG,
    QCORRECT,
    QWRONGPOS
} feedback_result;

// Wordle game functions
Trie *generateDict(const char *filename, int k, char *selected1, char *selected2);
char *guess(Trie *dict, int k);
feedback_result *getFeedback(const char *guess, const char *word1, const char *word2, int k);
void printFeedback(const feedback_result *f, int k);
bool checkWin(const feedback_result *f, int k);

#endif // WOORDLE_H
