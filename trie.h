// trie.h
#ifndef TRIE_H
#define TRIE_H

#define ALPHABET_SIZE 26
#define MAX_WORD_LEN 50
#define MAX_DICT_WORDS 100   // max words used for suggestions

typedef struct TrieNode {
    int isEndOfWord;
    struct TrieNode *children[ALPHABET_SIZE];
} TrieNode;

// Trie basic operations
TrieNode* createNode(void);
void insertWord(TrieNode *root, const char *word);
int  searchWord(TrieNode *root, const char *word);
int  deleteWord(TrieNode *root, const char *word);

// Show all words stored in trie
void showDictionary(TrieNode *root);

// Fill an array with all words from trie (linear DS)
void collectAllWords(TrieNode *root, char words[][MAX_WORD_LEN], int *count);

// Find best correction for a word (uses arrays + edit distance)
// Returns 1 if suggestion found, 0 otherwise. Suggested word in bestOut.
int getBestSuggestion(TrieNode *root, const char *input, char *bestOut);

// Free all memory
void freeTrie(TrieNode *root);

#endif
