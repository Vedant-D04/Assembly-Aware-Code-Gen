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
        if (type == LETTER && other.type == LETTER) {
            return value < other.value;
        }
        if (type == NUMBER && other.type == NUMBER) {
            return stoi(value) < stoi(other.value);
        }
        return type == NUMBER;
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

int main() {
    int n;
    cin >> n;
    string s0;
    cin >> s0;
    vector<string> s(n);
    for (int i = 0; i < n; ++i) {
        cin >> s[i];
    }

    auto s0Items = parseFileName(s0);

    for (const auto& fileName : s) {
        auto items = parseFileName(fileName);
        if (items == s0Items) {
            cout << "+" << endl;
        } else {
            int cmp = lexicographical_compare_three_way(items.begin(), items.end(), s0Items.begin(), s0Items.end());
            cout << (cmp < 0 ? "-" : "+") << endl;
        }
    }

    return 0;
}
