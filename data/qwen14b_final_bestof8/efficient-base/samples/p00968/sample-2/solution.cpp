#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>

using namespace std;

struct Item {
    bool isNumber;
    string value;

    Item(bool num, const string& val) : isNumber(num), value(val) {}

    bool operator<(const Item& other) const {
        if (isNumber != other.isNumber) {
            return !isNumber;
        }
        if (isNumber) {
            return stoll(value) < stoll(other.value);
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
                result.emplace_back(false, move(current));
                current.clear();
            }
            current += c;
        } else {
            if (!current.empty() && isdigit(current[0])) {
                result.emplace_back(true, move(current));
                current.clear();
            }
            current += c;
        }
    }
    if (!current.empty()) {
        result.emplace_back(isdigit(current[0]), move(current));
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> files(n + 1);
    for (int i = 0; i <= n; ++i) {
        cin >> files[i];
    }

    auto parsedFiles = vector<vector<Item>>(n + 1);
    for (int i = 0; i <= n; ++i) {
        parsedFiles[i] = parse(files[i]);
    }

    for (int i = 1; i <= n; ++i) {
        if (parsedFiles[i] < parsedFiles[0]) {
            cout << '+';
        } else {
            cout << '-';
        }
        cout << '\n';
    }

    return 0;
}
