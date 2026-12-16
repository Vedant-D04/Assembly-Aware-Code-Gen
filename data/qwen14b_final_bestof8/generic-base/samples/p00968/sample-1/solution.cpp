#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Item {
    bool isNumber;
    int numValue;
    string strValue;

    Item(bool isNumber, int numValue) : isNumber(isNumber), numValue(numValue), strValue("") {}
    Item(string strValue) : isNumber(false), numValue(0), strValue(strValue) {}

    bool operator<(const Item& other) const {
        if (isNumber != other.isNumber) return isNumber < other.isNumber;
        if (isNumber) return numValue < other.numValue;
        return strValue < other.strValue;
    }
};

vector<Item> parseName(const string& name) {
    vector<Item> items;
    for (size_t i = 0; i < name.size(); ++i) {
        if (isdigit(name[i])) {
            size_t j = i;
            while (j < name.size() && isdigit(name[j])) ++j;
            items.emplace_back(true, stoi(name.substr(i, j - i)));
            i = j - 1;
        } else {
            items.emplace_back(string(1, name[i]));
        }
    }
    return items;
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

    vector<Item> s0Items = parseName(s0);

    for (const auto& s : ss) {
        vector<Item> sItems = parseName(s);
        if (sItems < s0Items || sItems == s0Items) {
            cout << "-";
        } else {
            cout << "+";
        }
        cout << "\n";
    }

    return 0;
}
