#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "woordle.h"
#include "diction.h"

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
