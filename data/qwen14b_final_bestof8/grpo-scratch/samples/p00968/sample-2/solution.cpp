#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

enum ItemType {
    LETTER,
    NUMBER
};

struct Item {
    ItemType type;
    string value;

    bool operator<(const Item& other) const {
        if (type != other.type) {
            return type == NUMBER; // Numbers come before letters
        }
        if (type == LETTER) {
            return value < other.value; // Compare letters by ASCII
        }
        // Compare numbers by their numeric value
        return stoi(value) < stoi(other.value);
    }

    bool operator==(const Item& other) const {
        return type == other.type && value == other.value;
    }
};

vector<Item> parseFileName(const string& fileName) {
    vector<Item> items;
    for (size_t i = 0; i < fileName.size(); ++i) {
        if (isdigit(fileName[i])) {
            size_t j = i;
            while (j < fileName.size() && isdigit(fileName[j])) {
                ++j;
            }
            items.push_back({NUMBER, fileName.substr(i, j - i)});
            i = j - 1;
        } else {
            items.push_back({LETTER, string(1, fileName[i])});
        }
    }
    return items;
}

char compareFileNames(const vector<Item>& s0, const vector<Item>& si) {
    for (size_t i = 0; i < s0.size() || i < si.size(); ++i) {
        if (i >= s0.size()) {
            return '-';
        }
        if (i >= si.size()) {
            return '+';
        }
        if (s0[i] < si[i]) {
            return '-';
        }
        if (s0[i] > si[i]) {
            return '+';
        }
    }
    return '+';
}

int main() {
    int n;
    cin >> n;
    string s0;
    cin >> s0;
    vector<string> fileNames(n);
    for (int i = 0; i < n; ++i) {
        cin >> fileNames[i];
    }

    vector<Item> parsedS0 = parseFileName(s0);
    for (const auto& fileName : fileNames) {
        vector<Item> parsedSi = parseFileName(fileName);
        cout << compareFileNames(parsedS0, parsedSi) << endl;
    }

    return 0;
}
