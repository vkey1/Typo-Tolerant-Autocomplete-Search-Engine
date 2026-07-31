#include "../include/KMP.h"

using namespace std;

vector<int> KMP::computeLPS(const string& pattern) {

    int m = pattern.length();

    vector<int> lps(m, 0);

    int length = 0;
    int i = 1;

    while (i < m) {

        if (pattern[i] == pattern[length]) {

            length++;
            lps[i] = length;
            i++;

        }
        else {

            if (length != 0) {

                length = lps[length - 1];

            }
            else {

                lps[i] = 0;
                i++;

            }
        }
    }

    return lps;
}

bool KMP::search(const string& text,
                 const string& pattern) {

    if (pattern.empty())
        return true;

    vector<int> lps = computeLPS(pattern);

    int i = 0;
    int j = 0;

    while (i < text.length()) {

        if (text[i] == pattern[j]) {

            i++;
            j++;

            if (j == pattern.length()) {
                return true;
            }

        }
        else {

            if (j != 0) {

                j = lps[j - 1];

            }
            else {

                i++;

            }
        }
    }

    return false;
}