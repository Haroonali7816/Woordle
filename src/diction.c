# include<stdio.h>
# include<stdlib.h>
# include<ctype.h>
# include<stdbool.h>

// We start by declaring the data structure trie as given in the instruction.
typedef struct TrieNode {
    bool is_end;
    struct TrieNode *children[26];
} Trie;

// declare the functions as told in the project description.
Trie *create(void);
void insert(Trie *root, const char *word);
bool lookup(Trie *root, const char *word);
void destroy(Trie *root);

// I now declare a function that converts all characters to lowercase letters.
int char_lcase (char c){
    return tolower(c) - 'a';
}

// Now we complete the subtask 1 i.e create create function.
Trie *create(void) {
    Trie *Node = malloc(sizeof(Trie));
    if(!Node) return NULL;
    Node->is_end = false;
    for(int i =0;i<26;i++) Node->children[i] = NULL; //we make sure that all nodes are empty initially.
    return Node;
}

// We now move to the subtask 2 i.e Inserting the word.
void insert(Trie *root, const char *word){
    Trie *current = root; // set the current character as the root.
    for(int i=0;word[i];i++){
        int x = char_lcase(word[i]); // start looping in the next character in the input word
        if(x < 0 || x >= 26) continue; // if the character is not in the range 'a-z', ignore it.
        if(!current->children[x]) current->children[x] = create(); // if current child doesn't exist we create it.
        current = current->children[x]; // we move down in the trie structure.
    }
    current->is_end = true ; // once the word is finished and we reach the end, we finish the function program.
}

// We now move to the subtask 3 i.e Checking if we have already added a word or not.
bool lookup (Trie *root, const char *word){
    Trie *current = root; // We start checking by the first character which is root.
    if(!root) return false;
    for(int i=0;word[i]; i++) { 
        int y = char_lcase(word[i]); // again convert the current character to lowercase.
        if (y<0 || y >= 26) return false; // if the character is out of range,return false.
        if (!current ->children[y]) return false; // if the node doesn't exist for that character,fasle!
        current = current-> children[y]; // We move down to the next character.
    }
    return current->is_end;  // Once we have checked all the characters of the word we return true.
}

// We now move to the last subtask of this exercise i.e Destroy.

void destroy(Trie *root){
    if (!root) return; // if the root doesn't exist we return
    for(int i=0; i<26;i++) destroy(root->children[i]) ;
    // by initializing a for loop we destroy every children node one by one.
    

    free(root); // In the end we free the root.
}