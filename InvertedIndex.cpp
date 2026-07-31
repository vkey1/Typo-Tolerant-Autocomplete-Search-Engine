#include "../include/InvertedIndex.h"

#include <sstream>
#include <algorithm>
#include <unordered_set>

using namespace std;

void InvertedIndex::buildIndex(
    const vector<string>& documents) {
    documents = docs;

    for (int docID = 0; docID < documents.size(); docID++) {

        stringstream ss(documents[docID]);

        unordered_set<string> uniqueWords;

        string word;

        while (ss >> word) {

            transform(word.begin(),
                      word.end(),
                      word.begin(),
                      ::tolower);

            uniqueWords.insert(word);
        }

        for (const string& word : uniqueWords) {
            index[word].push_back(docID);
        }
    }
}

vector<int> InvertedIndex::search(const string& word) {

    string normalizedWord = word;

    transform(normalizedWord.begin(),
              normalizedWord.end(),
              normalizedWord.begin(),
              ::tolower);

    auto it = index.find(normalizedWord);

    if (it == index.end()) {
        return {};
    }

    return it->second;
}
const string& InvertedIndex::getDocument(int docID) const {
    return documents[docID];
}