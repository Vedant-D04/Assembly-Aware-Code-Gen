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

    bool operator<(const Item &other) const {
        if (type != other.type) {
            return type == NUMBER;
        }
        if (type == LETTER) {
            return value < other.value;
        }
        // Convert to integer for comparison
        int num1 = stoi(value);
        int num2 = stoi(other.value);
        return num1 < num2;
    }
};

vector<Item> parseFileName(const string &fileName) {
    vector<Item> items;
    for (char c : fileName) {
        if (isdigit(c)) {
            if (!items.empty() && items.back().type == NUMBER) {
                items.back().value += c;
            } else {
                items.push_back({NUMBER, string(1, c)});
            }
        } else {
            items.push_back({LETTER, string(1, c)});
        }
    }
    return items;
}

int main() {
    int n;
    cin >> n;
    string s0;
    cin.ignore(); // Consume newline
    getline(cin, s0);

    vector<string> fileNames(n);
    for (int i = 0; i < n; ++i) {
        getline(cin, fileNames[i]);
    }

    vector<Item> s0Items = parseFileName(s0);

    for (const auto &fileName : fileNames) {
        vector<Item> fileNameItems = parseFileName(fileName);
        bool comesBefore = false;

        for (size_t i = 0; i < min(s0Items.size(), fileNameItems.size()); ++i) {
            if (fileNameItems[i] < s0Items[i]) {
                comesBefore = true;
                break;
            }
            if (s0Items[i] < fileNameItems[i]) {
                break;
            }
        }

        if (!comesBefore && fileNameItems.size() < s0Items.size()) {
            comesBefore = true;
        }

        cout << (comesBefore ? '-' : '+') << '\n';
    }

    return 0;
}
