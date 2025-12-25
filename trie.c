// trie.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "trie.h"

static int charToIndex(char c) {
    if (c < 'a' || c > 'z') return -1;
    return c - 'a';
}

TrieNode* createNode(void) {
    TrieNode *node = (TrieNode*)malloc(sizeof(TrieNode));
    if (!node) return NULL;
    node->isEndOfWord = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++)
        node->children[i] = NULL;
    return node;
}

void insertWord(TrieNode *root, const char *word) {
    TrieNode *cur = root;
    for (int i = 0; word[i]; i++) {
        int idx = charToIndex(word[i]);
        if (idx == -1) continue;
        if (!cur->children[idx])
            cur->children[idx] = createNode();
        cur = cur->children[idx];
    }
    cur->isEndOfWord = 1;
}

int searchWord(TrieNode *root, const char *word) {
    TrieNode *cur = root;
    for (int i = 0; word[i]; i++) {
        int idx = charToIndex(word[i]);
        if (idx == -1) continue;
        if (!cur->children[idx]) return 0;
        cur = cur->children[idx];
    }
    return cur->isEndOfWord;
}

int deleteWord(TrieNode *root, const char *word) {
    TrieNode *cur = root;
    for (int i = 0; word[i]; i++) {
        int idx = charToIndex(word[i]);
        if (idx == -1) continue;
        if (!cur->children[idx]) return 0;
        cur = cur->children[idx];
    }
    if (!cur->isEndOfWord) return 0;
    cur->isEndOfWord = 0;
    return 1;
}

// ---------- DFS helpers ----------

static void dfsPrint(TrieNode *node, char *buf, int level) {
    if (!node) return;
    if (node->isEndOfWord) {
        buf[level] = '\0';
        printf("%s\n", buf);
    }
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i]) {
            buf[level] = 'a' + i;
            dfsPrint(node->children[i], buf, level + 1);
        }
    }
}

void showDictionary(TrieNode *root) {
    char buf[MAX_WORD_LEN];
    printf("\nDictionary words:\n");
    dfsPrint(root, buf, 0);
}

static void dfsCollect(TrieNode *node, char *buf, int level,
                       char words[][MAX_WORD_LEN], int *count) {
    if (!node || *count >= MAX_DICT_WORDS) return;
    if (node->isEndOfWord) {
        buf[level] = '\0';
        strcpy(words[*count], buf);
        (*count)++;
        if (*count >= MAX_DICT_WORDS) return;
    }
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i]) {
            buf[level] = 'a' + i;
            dfsCollect(node->children[i], buf, level + 1, words, count);
            if (*count >= MAX_DICT_WORDS) return;
        }
    }
}

void collectAllWords(TrieNode *root, char words[][MAX_WORD_LEN], int *count) {
    char buf[MAX_WORD_LEN];
    *count = 0;
    dfsCollect(root, buf, 0, words, count);
}

// ---------- edit distance + suggestion ----------

static int min3(int a, int b, int c) {
    int m = a;
    if (b < m) m = b;
    if (c < m) m = c;
    return m;
}

static int editDistance(const char *a, const char *b) {
    int n = (int)strlen(a), m = (int)strlen(b);
    if (n > MAX_WORD_LEN - 1) n = MAX_WORD_LEN - 1;
    if (m > MAX_WORD_LEN - 1) m = MAX_WORD_LEN - 1;

    int dp[MAX_WORD_LEN + 1][MAX_WORD_LEN + 1];

    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            dp[i][j] = min3(
                dp[i - 1][j] + 1,
                dp[i][j - 1] + 1,
                dp[i - 1][j - 1] + cost
            );
        }
    }
    return dp[n][m];
}

int getBestSuggestion(TrieNode *root, const char *input, char *bestOut) {
    char words[MAX_DICT_WORDS][MAX_WORD_LEN];
    int count = 0;
    collectAllWords(root, words, &count);
    if (count == 0) return 0;

    int bestIdx = -1, bestDist = 1000;
    for (int i = 0; i < count; i++) {
        int d = editDistance(input, words[i]);
        if (d < bestDist) {
            bestDist = d;
            bestIdx = i;
        }
    }
    if (bestIdx != -1 && bestDist <= 3) {
        strcpy(bestOut, words[bestIdx]);
        return 1;
    }
    return 0;
}

void freeTrie(TrieNode *root) {
    if (!root) return;
    for (int i = 0; i < ALPHABET_SIZE; i++)
        freeTrie(root->children[i]);
    free(root);
}
