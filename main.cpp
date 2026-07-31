#include <iostream>
#include <vector>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm> // Required for std::transform
#include <cctype>    // Required for ::tolower

#include "../include/Trie.h"
#include "../include/Levenshtein.h"
#include "../include/InvertedIndex.h"
#include "../include/KMP.h"

using namespace std;

int main() {

    vector<string> dictionary = {
        "apple",
        "application",
        "apply",
        "banana",
        "orange",
        "grape",
        "computer",
        "science",
        "algorithm",
        "search"
    };

    vector<string> documents = {
        "Apple is a healthy fruit.",
        "Algorithms are fundamental to computer science.",
        "Search engines use inverted indexes.",
        "Bananas and oranges are rich in vitamins.",
        "Trie data structures support efficient autocomplete."
    };

    Trie trie;

    for (const string& word : dictionary) {
        trie.insert(word);
    }

    InvertedIndex invertedIndex;
    invertedIndex.buildIndex(documents);

    string query;

    cout << "Enter search query: ";
    cin >> query;

    // Standardize the query to lowercase immediately
    transform(query.begin(), query.end(), query.begin(), ::tolower);

    if (!trie.search(query)) {

        cout << "\nWord not found.\n";

        string suggestion =
            Levenshtein::getBestMatch(query, dictionary);

        cout << "Did you mean: "
             << suggestion
             << " ?\n";

        query = suggestion;
    }

    cout << "\nAutocomplete Suggestions:\n";

    vector<string> suggestions =
        trie.autocomplete(query);

    for (const string& word : suggestions) {
        cout << word << endl;
    }

    cout << "\nMatching Documents:\n";

    vector<int> candidateDocs =
        invertedIndex.search(query);

    bool found = false;

    for (int docID : candidateDocs) {

        const string& document =
            invertedIndex.getDocument(docID);

        // FIX: Create a lowercase copy of the document for KMP
        string lowerDoc = document;
        transform(lowerDoc.begin(), lowerDoc.end(), lowerDoc.begin(), ::tolower);

        // Run KMP on the lowercase copy, against the lowercase query
        if (KMP::search(lowerDoc, query)) {

            // Print the original, beautifully formatted document
            cout << "- "
                 << document
                 << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "No exact document matches found.\n";
    }

    return 0;
}
#include "../include/Trie.h"
#include "../include/Levenshtein.h"
#include "../include/InvertedIndex.h"
#include "../include/KMP.h"

using namespace std;

int main() {

    vector<string> dictionary = {
        "apple",
        "application",
        "apply",
        "banana",
        "orange",
        "grape",
        "computer",
        "science",
        "algorithm",
        "search"
    };

    vector<string> documents = {
        "Apple is a healthy fruit.",
        "Algorithms are fundamental to computer science.",
        "Search engines use inverted indexes.",
        "Bananas and oranges are rich in vitamins.",
        "Trie data structures support efficient autocomplete."
    };

    Trie trie;

    for (const string& word : dictionary) {
        trie.insert(word);
    }

    InvertedIndex invertedIndex;
    invertedIndex.buildIndex(documents);

    string query;

    cout << "Enter search query: ";
    cin >> query;

    if (!trie.search(query)) {

        cout << "\nWord not found.\n";

        string suggestion =
            Levenshtein::getBestMatch(query, dictionary);

        cout << "Did you mean: "
             << suggestion
             << " ?\n";

        query = suggestion;
    }

    cout << "\nAutocomplete Suggestions:\n";

    vector<string> suggestions =
        trie.autocomplete(query);

    for (const string& word : suggestions) {
        cout << word << endl;
    }

    cout << "\nMatching Documents:\n";

    vector<int> candidateDocs =
        invertedIndex.search(query);

    bool found = false;

    for (int docID : candidateDocs) {

        const string& document =
            invertedIndex.getDocument(docID);

        if (KMP::search(document, query)) {

            cout << "- "
                 << document
                 << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "No exact document matches found.\n";
    }

    return 0;
}