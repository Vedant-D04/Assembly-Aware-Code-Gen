#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

enum class ItemType {
    LETTER,
    NUMBER
};

struct Item {
    ItemType type;
    string value;

    bool operator<(const Item& other) const {
        if (type == other.type) {
            if (type == ItemType::LETTER) {
                return value < other.value;
            } else {
                return stoi(value) < stoi(other.value);
            }
        }
        return type == ItemType::NUMBER;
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
            items.push_back({ItemType::NUMBER, fileName.substr(i, j - i)});
            i = j - 1;
        } else {
            items.push_back({ItemType::LETTER, string(1, fileName[i])});
        }
    }
    return items;
}

int main() {
    int n;
    cin >> n;
    string s0;
    cin >> s0;
    vector<string> s(n);
    for (int i = 0; i < n; ++i) {
        cin >> s[i];
    }

    vector<Item> s0Items = parseFileName(s0);

    for (const auto& fileName : s) {
        vector<Item> items = parseFileName(fileName);
        if (items == s0Items) {
            cout << "+" << endl;
        } else if (lexicographical_compare(items.begin(), items.end(), s0Items.begin(), s0Items.end())) {
            cout << "-" << endl;
        } else {
            cout << "+" << endl;
        }
    }

    return 0;
}
