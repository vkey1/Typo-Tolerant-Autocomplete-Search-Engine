#ifndef INVERTEDINDEX_H
#define INVERTEDINDEX_H

#include <unordered_map>
#include <vector>
#include <string>

class InvertedIndex {

private:

    std::unordered_map<
        std::string,
        std::vector<int>
    > index;
    std::vector<std::string> documents;

public:

    void buildIndex(const std::vector<std::string>& documents);

    std::vector<int> search(const std::string& word);
    const std::string& getDocument(int docID) const;

};

#endif