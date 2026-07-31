#ifndef LEVENSHTEIN_H
#define LEVENSHTEIN_H

#include <string>
#include <vector>

class Levenshtein {
public:
    static int distance(const std::string& word1,
                        const std::string& word2);

    static std::string getBestMatch(
        const std::string& query,
        const std::vector<std::string>& dictionary);
};

#endif