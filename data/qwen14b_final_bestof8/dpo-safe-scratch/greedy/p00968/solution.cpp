#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Item {
    bool isNumber;
    string value;

    Item(bool num, const string& val) : isNumber(num), value(val) {}

    bool operator<(const Item& other) const {
        if (isNumber != other.isNumber) {
            return !isNumber; // Numbers come before letters
        }
        if (isNumber) {
            return stoi(value) < stoi(other.value); // Compare numeric values
        }
        return value < other.value; // Compare lexicographically
    }
};

vector<Item> parseFileName(const string& fileName) {
    vector<Item> items;
    string current;
    for (char c : fileName) {
        if (isdigit(c)) {
            if (!current.empty() && !isdigit(current[0])) {
                items.emplace_back(false, current);
                current.clear();
            }
            current += c;
        } else {
            if (!current.empty() && isdigit(current[0])) {
                items.emplace_back(true, current);
                current.clear();
            }
            current += c;
        }
    }
    if (!current.empty()) {
        items.emplace_back(isdigit(current[0]), current);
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
        } else if (lexicographical_compare(items.begin(), items.end(), s0Items.begin(), s0Items.end())) {
            cout << "-" << endl;
        } else {
            cout << "+" << endl;
        }
    }

    return 0;
}
