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
            return type < other.type;
        }
        if (type == LETTER) {
            return value < other.value;
        }
        // Convert to numbers for comparison
        int num1 = stoi(value);
        int num2 = stoi(other.value);
        return num1 < num2;
    }

    bool operator==(const Item& other) const {
        return type == other.type && value == other.value;
    }
};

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
    cin >> s0;
    vector<string> s(n);
    for (int i = 0; i < n; ++i) {
        cin >> s[i];
    }

    auto s0Items = parseFileName(s0);

    for (const auto& fileName : s) {
        auto items = parseFileName(fileName);
        bool comesBefore = false;
        for (size_t i = 0; i < min(items.size(), s0Items.size()); ++i) {
            if (items[i] < s0Items[i]) {
                comesBefore = true;
                break;
            } else if (items[i] > s0Items[i]) {
                comesBefore = false;
                break;
            }
        }
        if (!comesBefore && items.size() < s0Items.size()) {
            comesBefore = true;
        }
        cout << (comesBefore ? '-' : '+') << endl;
    }

    return 0;
}
