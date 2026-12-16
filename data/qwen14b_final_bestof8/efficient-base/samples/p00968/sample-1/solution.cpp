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
        if (isNumber != other.isNumber) return isNumber < other.isNumber;
        if (isNumber) {
            return stoi(value) < stoi(other.value);
        }
        return value < other.value;
    }
};

vector<Item> parse(const string& s) {
    vector<Item> result;
    string current;
    for (char c : s) {
        if (isdigit(c)) {
            if (!current.empty() && !isdigit(current[0])) {
                result.emplace_back(false, current);
                current.clear();
            }
            current += c;
        } else {
            if (!current.empty() && isdigit(current[0])) {
                result.emplace_back(true, current);
                current.clear();
            }
            current += c;
        }
    }
    if (!current.empty()) {
        result.emplace_back(isdigit(current[0]), current);
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore();

    string s0;
    getline(cin, s0);
    vector<Item> s0Items = parse(s0);

    for (int i = 0; i < n; ++i) {
        string si;
        getline(cin, si);
        vector<Item> siItems = parse(si);

        int cmp = lexicographical_compare_three_way(begin(s0Items), end(s0Items), begin(siItems), end(siItems));
        cout << (cmp <= 0 ? '+' : '-') << '\n';
    }

    return 0;
}
