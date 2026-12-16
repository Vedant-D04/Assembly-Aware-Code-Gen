#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Item {
    bool isNumber;
    string value;
};

vector<Item> parse(const string& s) {
    vector<Item> items;
    for (int i = 0; i < s.size(); ++i) {
        if (isdigit(s[i])) {
            int j = i;
            while (j < s.size() && isdigit(s[j])) ++j;
            items.push_back({true, s.substr(i, j - i)});
            i = j - 1;
        } else {
            items.push_back({false, string(1, s[i])});
        }
    }
    return items;
}

bool compareItems(const Item& a, const Item& b) {
    if (a.isNumber != b.isNumber) return a.isNumber;
    if (a.isNumber) return stoi(a.value) < stoi(b.value);
    return a.value < b.value;
}

bool compareFiles(const string& a, const string& b) {
    auto itemsA = parse(a);
    auto itemsB = parse(b);
    for (int i = 0; i < min(itemsA.size(), itemsB.size()); ++i) {
        if (itemsA[i] != itemsB[i]) return compareItems(itemsA[i], itemsB[i]);
    }
    return itemsA.size() < itemsB.size();
}

int main() {
    int n;
    cin >> n;
    string s0;
    cin >> s0;
    vector<string> files(n);
    for (auto& s : files) cin >> s;

    for (const auto& s : files) {
        cout << (compareFiles(s, s0) ? '-' : '+') << '\n';
    }

    return 0;
}
