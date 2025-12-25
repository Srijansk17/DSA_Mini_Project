// main.c
#include <stdio.h>
#include <string.h>
#include "trie.h"

void trim(char *s) {
    size_t n = strlen(s);
    if (n > 0 && s[n - 1] == '\n') s[n - 1] = '\0';
}

void lowerStr(char *s) {
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] = s[i] - 'A' + 'a';
}

int main() {
    TrieNode *root = createNode();
    if (!root) {
        printf("Failed to create trie.\n");
        return 1;
    }

    int choice;
    char word[MAX_WORD_LEN];
    char suggestion[MAX_WORD_LEN];

    while (1) {
        printf("\n--- Auto-Correct Typing Assistant ---\n");
        printf("1. Add word\n");
        printf("2. Delete word\n");
        printf("3. Show dictionary\n");
        printf("4. Auto-correct / Suggest word\n");
        printf("5. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) break;
        getchar(); // remove '\n' after number

        if (choice == 1) {          // Add word
            printf("Enter word: ");
            if (!fgets(word, sizeof(word), stdin)) continue;
            trim(word);
            lowerStr(word);
            insertWord(root, word);
            printf("Word added.\n");

        } else if (choice == 2) {   // Delete word
            printf("Enter word: ");
            if (!fgets(word, sizeof(word), stdin)) continue;
            trim(word);
            lowerStr(word);
            if (deleteWord(root, word))
                printf("Word deleted.\n");
            else
                printf("Word not found.\n");

        } else if (choice == 3) {   // Show dictionary
            showDictionary(root);

        } else if (choice == 4) {   // Auto-correct / Suggest
            printf("Enter word: ");
            if (!fgets(word, sizeof(word), stdin)) continue;
            trim(word);
            lowerStr(word);

            if (searchWord(root, word)) {
                printf("Word is correct.\n");
            } else if (getBestSuggestion(root, word, suggestion)) {
                printf("Did you mean: %s ?\n", suggestion);
            } else {
                printf("No close match found. You may add this word.\n");
            }

        } else if (choice == 5) {   // Exit
            break;

        } else {
            printf("Invalid choice.\n");
        }
    }

    freeTrie(root);
    return 0;
}
