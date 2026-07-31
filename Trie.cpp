#include "../include/Trie.h"

TrieNode::TrieNode() : isEndOfWord(false) {
    for (int i = 0; i < 26; i++) {
        children[i] = nullptr;
    }
}

Trie::Trie() {
    root = new TrieNode();
}

void Trie::insert(const string& word) {
    TrieNode* current = root;

    for (char c : word) {
        int index = c - 'a';

        if (current->children[index] == nullptr) {
            current->children[index] = new TrieNode();
        }

        current = current->children[index];
    }

    current->isEndOfWord = true;
}

bool Trie::search(const string& word) {
    TrieNode* current = root;

    for (char c : word) {
        int index = c - 'a';

        if (current->children[index] == nullptr) {
            return false;
        }

        current = current->children[index];
    }

    return current->isEndOfWord;
}

bool Trie::startsWith(const string& prefix) {
    TrieNode* current = root;

    for (char c : prefix) {
        int index = c - 'a';

        if (current->children[index] == nullptr) {
            return false;
        }

        current = current->children[index];
    }

    return true;
}

void Trie::dfs(TrieNode* node,
               string currentWord,
               vector<string>& suggestions) {

    if (node == nullptr)
        return;

    if (node->isEndOfWord)
        suggestions.push_back(currentWord);

    for (int i = 0; i < 26; i++) {
        if (node->children[i] != nullptr) {
            dfs(node->children[i],
                currentWord + char('a' + i),
                suggestions);
        }
    }
}

vector<string> Trie::autocomplete(const string& prefix) {

    TrieNode* current = root;

    for (char c : prefix) {

        int index = c - 'a';

        if (current->children[index] == nullptr) {
            return {};
        }

        current = current->children[index];
    }

    vector<string> suggestions;

    dfs(current,
        prefix,
        suggestions);

    return suggestions;
}