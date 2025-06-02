// diction.h
#ifndef DICTION_H
#define DICTION_H

#include <stdbool.h>

// Trie structure
typedef struct TrieNode {
    bool is_end;
    struct TrieNode *children[26];
} Trie;

// Trie operations
Trie *create(void);
void insert(Trie *root, const char *word);
bool lookup(Trie *root, const char *word);
void destroy(Trie *root);

#endif // DICTION_H
