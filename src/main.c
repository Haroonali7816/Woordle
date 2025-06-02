#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Forward declaration only — tells compiler the struct exists elsewhere
struct TrieNode;
typedef struct TrieNode Trie;

// Forward declaration only — enum defined elsewhere
enum feedback_result;
typedef enum feedback_result feedback_result;

// Declare external functions — only declarations, not definitions
extern Trie *create(void);
extern void insert(Trie *root, const char *word);
extern bool lookup(Trie *root, const char *word);
extern void destroy(Trie *root);

extern Trie *generateDict(char *filename, int k, char *selected1, char *selected2);
extern char *guess(Trie *dict, int k);
extern feedback_result *getFeedback(char *guess, char *word1, char *word2, int k);
extern void printFeedback(feedback_result *f, int k);
extern bool checkWin(feedback_result *f, int k);

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s [k] [file] [quantum]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    srand48(time(NULL));
    int k = atoi(argv[1]);
    char *filename = argv[2];
    bool quantum = (argc > 3 && (argv[3][0] == 'y' || argv[3][0] == 'Y' || argv[3][0] == '1' || argv[3][0] == 't' || argv[3][0] == 'T'));

    char *selected = malloc(k + 1);
    char *selected2 = quantum ? malloc(k + 1) : NULL;

    Trie *set = generateDict(filename, k, selected, selected2);

    printf("The selected word is \"%s\". (Do not tell anyone)\n", selected);
    if (quantum) printf("The selected dual word is \"%s\". (Do not tell anyone)\n", selected2);

    int rounds = 0;
    while (true) {
        char *g = guess(set, k);
        feedback_result *f = getFeedback(g, selected, selected2, k);
        printFeedback(f, k);
        rounds++;
        if (checkWin(f, k)) {
            free(f);
            break;
        }
        free(f);
    }

    printf("You needed %d attempts.\n", rounds);
    destroy(set);
    free(selected);
    if (selected2) free(selected2);

    return EXIT_SUCCESS;
}
