#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Item {
    bool isNumber;
    string value;
};

vector<Item> parseFileName(const string& fileName) {
    vector<Item> items;
    int n = fileName.size();
    for (int i = 0; i < n;) {
        if (isdigit(fileName[i])) {
            int j = i;
            while (j < n && isdigit(fileName[j])) ++j;
            items.push_back({true, fileName.substr(i, j - i)});
            i = j;
        } else {
            items.push_back({false, string(1, fileName[i])});
            ++i;
        }
    }
    return items;
}

bool compareItems(const Item& a, const Item& b) {
    if (a.isNumber != b.isNumber) return a.isNumber < b.isNumber;
    if (a.isNumber) {
        return stoi(a.value) < stoi(b.value);
    }
    return a.value < b.value;
}

bool compareFileNames(const string& s1, const string& s2) {
    auto items1 = parseFileName(s1);
    auto items2 = parseFileName(s2);
    int n1 = items1.size(), n2 = items2.size();
    for (int i = 0; i < min(n1, n2); ++i) {
        if (items1[i] != items2[i]) return compareItems(items1[i], items2[i]);
    }
    return n1 <= n2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    string s0;
    cin >> s0;
    vector<string> s(n);
    for (int i = 0; i < n; ++i) {
        cin >> s[i];
    }

    for (const auto& si : s) {
        if (compareFileNames(si, s0)) {
            cout << "-\n";
        } else {
            cout << "+\n";
        }
    }

    return 0;
}
