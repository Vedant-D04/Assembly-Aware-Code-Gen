#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Item {
    bool isNumber;
    string value;

    Item(bool isNumber, const string& value) : isNumber(isNumber), value(value) {}
};

vector<Item> split(const string& s) {
    vector<Item> result;
    for (int i = 0; i < s.size(); ++i) {
        if (isdigit(s[i])) {
            int j = i;
            while (j < s.size() && isdigit(s[j])) ++j;
            result.emplace_back(true, s.substr(i, j - i));
            i = j - 1;
        } else {
            result.emplace_back(false, s.substr(i, 1));
        }
    }
    return result;
}

bool compareItems(const Item& a, const Item& b) {
    if (a.isNumber != b.isNumber) return a.isNumber < b.isNumber;
    if (!a.isNumber) return a.value < b.value;
    return stoi(a.value) < stoi(b.value);
}

bool compareFileNames(const string& s1, const string& s2) {
    auto items1 = split(s1);
    auto items2 = split(s2);
    for (int i = 0; i < min(items1.size(), items2.size()); ++i) {
        if (compareItems(items1[i], items2[i])) return true;
        if (compareItems(items2[i], items1[i])) return false;
    }
    return items1.size() <= items2.size();
}

int main() {
    int n;
    cin >> n;
    string s0;
    cin >> s0;
    vector<string> ss(n);
    for (int i = 0; i < n; ++i) {
        cin >> ss[i];
    }

    for (const auto& s : ss) {
        if (compareFileNames(s, s0)) {
            cout << '-';
        } else {
            cout << '+';
        }
        cout << '\n';
    }

    return 0;
}
