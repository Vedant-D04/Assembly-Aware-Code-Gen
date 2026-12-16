#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Item {
    bool is_number;
    string value;
};

vector<Item> parse(const string& s) {
    vector<Item> items;
    for (size_t i = 0; i < s.size(); ) {
        if (isdigit(s[i])) {
            size_t j = i;
            while (j < s.size() && isdigit(s[j])) ++j;
            items.push_back({true, s.substr(i, j - i)});
            i = j;
        } else {
            items.push_back({false, string(1, s[i])});
            ++i;
        }
    }
    return items;
}

int compare_items(const Item& a, const Item& b) {
    if (a.is_number != b.is_number) {
        return a.is_number ? -1 : 1;
    }
    if (a.is_number) {
        return stoi(a.value) - stoi(b.value);
    }
    return a.value.compare(b.value);
}

int compare(const string& s1, const string& s2) {
    auto items1 = parse(s1);
    auto items2 = parse(s2);
    size_t i = 0, j = 0;
    while (i < items1.size() && j < items2.size()) {
        int cmp = compare_items(items1[i], items2[j]);
        if (cmp != 0) return cmp;
        ++i;
        ++j;
    }
    if (i == items1.size() && j == items2.size()) return 0;
    if (i == items1.size()) return -1;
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
        cout << (compare(s, s0) <= 0 ? '-' : '+') << '\n';
    }
    return 0;
}
