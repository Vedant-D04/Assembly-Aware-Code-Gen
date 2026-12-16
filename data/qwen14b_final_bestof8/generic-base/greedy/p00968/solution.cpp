#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Item {
    bool isNumber;
    string value;
};

vector<Item> parseFileName(const string& s) {
    vector<Item> items;
    for (size_t i = 0; i < s.size(); ++i) {
        if (isdigit(s[i])) {
            size_t j = i;
            while (j < s.size() && isdigit(s[j])) ++j;
            items.push_back({true, s.substr(i, j - i)});
            i = j - 1;
        } else {
            items.push_back({false, string(1, s[i])});
        }
    }
    return items;
}

int compareItems(const Item& a, const Item& b) {
    if (a.isNumber != b.isNumber) {
        return a.isNumber ? -1 : 1;
    }
    if (a.isNumber) {
        return stoi(a.value) - stoi(b.value);
    }
    return a.value.compare(b.value);
}

int compareFileNames(const string& s0, const string& s1) {
    auto items0 = parseFileName(s0);
    auto items1 = parseFileName(s1);
    size_t i = 0, j = 0;
    while (i < items0.size() && j < items1.size()) {
        int cmp = compareItems(items0[i], items1[j]);
        if (cmp != 0) return cmp;
        ++i;
        ++j;
    }
    if (i == items0.size()) return j == items1.size() ? 0 : -1;
    return 1;
}

int main() {
    int n;
    cin >> n;
    string s0;
    cin >> s0;
    vector<string> ss(n);
    for (auto& s : ss) cin >> s;
    
    for (const auto& s : ss) {
        cout << (compareFileNames(s, s0) <= 0 ? '-' : '+') << '\n';
    }
    
    return 0;
}
