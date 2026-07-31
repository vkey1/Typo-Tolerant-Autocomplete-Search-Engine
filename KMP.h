#ifndef KMP_H
#define KMP_H

#include <string>
#include <vector>

class KMP {

private:

    static std::vector<int> computeLPS(const std::string& pattern);

public:

    static bool search(const std::string& text,
                       const std::string& pattern);

};

#endif