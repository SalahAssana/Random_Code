#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a Trie node
typedef struct {
    int isEndOfWord;
    char ch;
    struct TrieNode* children[26];
} TrieNode;

// Function to create a new Trie node
TrieNode* trieCreateNode() {
    TrieNode* node = (TrieNode*)malloc(sizeof(TrieNode));
    node->isEndOfWord = 0;
    node->ch = '\0';
    for(int i=0; i<26; i++) {
        node->children[i] = NULL;
    }
    return node;
}

// Function to insert a word into the Trie
void trieInsert(TrieNode** root, char* word) {
    TrieNode* node = *root;
    int len = strlen(word);
    for(int i=0; i<len; i++) {
        int index = word[i] - 'a';
        if(node->children[index] == NULL) {
            node->children[index] = trieCreateNode();
        }
        node = node->children[index];
    }
    node->isEndOfWord = 1;
}

// Function to search for a word in the Trie
int trieSearch(TrieNode* root, char* word) {
    TrieNode* node = root;
    int len = strlen(word);
    for(int i=0; i<len; i++) {
        int index = word[i] - 'a';
        if(node->children[index] == NULL) {
            return 0;
        }
        node = node->children[index];
    }
    return node->isEndOfWord;
}

// Function to print the Trie
void triePrint(TrieNode* root, char* prefix) {
    if(root == NULL) {
        return;
    }
    for(int i=0; i<26; i++) {
        if(root->children[i] != NULL) {
            triePrint(root->children[i], strcat(strcpy(prefix, prefix ? (prefix + 1) : ""), (i+'a')+""));
        }
    }
}

// Function to get the size of the Trie
int trieSize(TrieNode* root) {
    int count = 0;
    for(int i=0; i<26; i++) {
        if(root->children[i] != NULL) {
            count += trieSize(root->children[i]);
        } else {
            count++;
        }
    }
    return count;
}

int main() {
    TrieNode* root = trieCreateNode();
    char words[][20] = {"apple", "banana", "cherry", "date"};
    for(int i=0; i<4; i++) {
        trieInsert(&root, words[i]);
    }
    
    printf("Is 'apple' in the Trie? %d\n", trieSearch(root, "apple"));
    printf("Is 'grape' in the Trie? %d\n", trieSearch(root, "grape"));
    
    printf("\nPrint the Trie:\n");
    triePrint(root, "");
    
    printf("\nThe size of the Trie: %d\n", trieSize(root));
    
    return 0;
}