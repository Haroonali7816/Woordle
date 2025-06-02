# include<stdio.h>
# include<stdlib.h>
# include<ctype.h>
# include<stdbool.h>
# include "diction.h"

// I now declare a function that converts all characters to lowercase letters.
int char_lcase(char c){
    return tolower(c) - 'a';
}

// Now we complete the subtask 1 i.e create function.
Trie *create(void) {
    Trie *Node = malloc(sizeof(Trie));
    if(!Node) return NULL;
    Node->is_end = false;
    for(int i =0;i<26;i++) Node->children[i] = NULL; // we make sure that all child nodes are initially null.
    return Node;
}

// We now move to the subtask 2 i.e Inserting the word.
void insert(Trie *root, const char *word){
    Trie *current = root; // set the current character as the root.
    for(int i=0;word[i];i++){
        int x = char_lcase(word[i]); // start looping through each character of the input word
        if(x < 0 || x >= 26) continue; // if the character is not in the range 'a-z', ignore it.
        if(!current->children[x]) current->children[x] = create(); // if current child doesn't exist, we create it.
        current = current->children[x]; // move to the next node
    }
    current->is_end = true; // once the word is finished, mark the end
}

// We now move to the subtask 3 i.e Checking if we have already added a word or not.
bool lookup(Trie *root, const char *word){
    Trie *current = root; // We start checking from the root.
    if(!root) return false;
    for(int i=0;word[i]; i++) { 
        int y = char_lcase(word[i]); // convert the current character to lowercase.
        if (y<0 || y >= 26) return false; // out of range
        if (!current->children[y]) return false; // if the node doesn't exist, return false
        current = current->children[y]; // move to the next character
    }
    return current->is_end;  // if we reached the end, return true
}

// We now move to the last subtask i.e destroy the Trie.
void destroy(Trie *root){
    if (!root) return; // if root is null, return
    for(int i=0; i<26;i++) destroy(root->children[i]); // destroy all children recursively
    free(root); // free the current node
}

