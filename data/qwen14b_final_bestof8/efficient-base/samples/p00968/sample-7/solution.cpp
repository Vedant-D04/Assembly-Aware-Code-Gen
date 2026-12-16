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
            return !isNumber;
        }
        if (isNumber) {
            return stoll(value) < stoll(other.value);
        }
        return value < other.value;
    }

    bool operator==(const Item& other) const {
        return isNumber == other.isNumber && value == other.value;
    }
};

vector<Item> parseFileName(const string& s) {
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
    for (auto& file : files) {
        cin >> file;
    }

    auto baseItems = parseFileName(files[0]);

    for (int i = 1; i <= n; ++i) {
        auto currentItems = parseFileName(files[i]);
        bool comesBefore = true;
        for (size_t j = 0; j < max(baseItems.size(), currentItems.size()); ++j) {
            if (j >= baseItems.size()) {
                cout << '-' << '\n';
                comesBefore = false;
                break;
            }
            if (j >= currentItems.size()) {
                cout << '+' << '\n';
                comesBefore = false;
                break;
            }
            if (baseItems[j] < currentItems[j]) {
                cout << '-' << '\n';
                comesBefore = false;
                break;
            }
            if (currentItems[j] < baseItems[j]) {
                cout << '+' << '\n';
                comesBefore = false;
                break;
            }
        }
        if (comesBefore) {
            cout << '+' << '\n';
        }
    }

    return 0;
}
