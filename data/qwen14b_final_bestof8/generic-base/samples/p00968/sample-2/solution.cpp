#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

enum ItemType { LETTER, NUMBER };

struct Item {
    ItemType type;
    string value;
};

bool compareItems(const Item& a, const Item& b) {
    if (a.type == LETTER && b.type == LETTER) {
        return a.value < b.value;
    }
    if (a.type == NUMBER && b.type == NUMBER) {
        return stoi(a.value) < stoi(b.value);
    }
    return a.type == NUMBER;
}

vector<Item> parseFileName(const string& fileName) {
    vector<Item> items;
    string current;
    for (char c : fileName) {
        if (isdigit(c)) {
            if (!current.empty() && !isdigit(current[0])) {
                items.push_back({LETTER, current});
                current.clear();
            }
            current += c;
        } else {
            if (!current.empty() && isdigit(current[0])) {
                items.push_back({NUMBER, current});
                current.clear();
            }
            current += c;
        }
    }
    if (!current.empty()) {
        items.push_back(isdigit(current[0]) ? Item{NUMBER, current} : Item{LETTER, current});
    }
    return items;
}

int main() {
    int n;
    cin >> n;
    string s0;
    cin.ignore();
    getline(cin, s0);
    vector<string> files(n);
    for (auto& file : files) {
        getline(cin, file);
    }

    vector<Item> s0Items = parseFileName(s0);

    for (const auto& file : files) {
        vector<Item> fileItems = parseFileName(file);
        bool comesBefore = false;
        for (size_t i = 0; i < min(s0Items.size(), fileItems.size()); ++i) {
            if (s0Items[i] != fileItems[i]) {
                comesBefore = compareItems(fileItems[i], s0Items[i]);
                break;
            }
        }
        if (!comesBefore && fileItems.size() < s0Items.size()) {
            comesBefore = true;
        }
        cout << (comesBefore ? '-' : '+') << '\n';
    }

    return 0;
}
