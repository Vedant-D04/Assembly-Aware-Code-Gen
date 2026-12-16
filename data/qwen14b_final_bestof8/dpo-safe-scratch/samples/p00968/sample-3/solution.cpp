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
    for (char c : fileName) {
        if (isdigit(c)) {
            if (!items.empty() && items.back().type == ItemType::NUMBER) {
                items.back().value += c;
            } else {
                items.push_back({ItemType::NUMBER, string(1, c)});
            }
        } else {
            items.push_back({ItemType::LETTER, string(1, c)});
        }
    }
    return items;
}

int main() {
    int n;
    cin >> n;
    vector<string> fileNames(n + 1);
    for (int i = 0; i <= n; ++i) {
        cin >> fileNames[i];
    }

    vector<Item> targetItems = parseFileName(fileNames[0]);

    for (int i = 1; i <= n; ++i) {
        vector<Item> currentItems = parseFileName(fileNames[i]);
        if (currentItems < targetItems || currentItems == targetItems) {
            cout << "+" << endl;
        } else {
            cout << "-" << endl;
        }
    }

    return 0;
}
