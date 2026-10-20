#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

bool isLexicographical(const vector<string>& words, const unordered_map<char, char>& mapping) {
    vector<string> transformedWords;
    for (const auto& word : words) {
        string transformed;
        for (char c : word) {
            transformed += mapping.at(c);
        }
        transformedWords.push_back(transformed);
    }

    for (size_t i = 0; i < transformedWords.size() - 1; ++i) {
        if (transformedWords[i] > transformedWords[i + 1]) {
            return false;
        }
    }
    return true;
}

int main() {
    int n;
    while (cin >> n && n != 0) {
        vector<string> words(n);
        for (int i = 0; i < n; ++i) {
            cin >> words[i];
        }

        unordered_map<char, char> mapping;
        char original = 'a';
        for (char c : words[0]) {
            mapping[c] = original++;
        }

        bool result = isLexicographical(words, mapping);
        cout << (result ? "yes" : "no") << endl;
    }
    return 0;
}
