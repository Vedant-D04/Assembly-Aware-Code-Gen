#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

enum class ItemType { Letter, Number };

struct Item {
    ItemType type;
    string value;
};

vector<Item> parseFileName(const string& fileName) {
    vector<Item> items;
    for (size_t i = 0; i < fileName.size(); ++i) {
        if (isdigit(fileName[i])) {
            size_t j = i;
            while (j < fileName.size() && isdigit(fileName[j])) {
                ++j;
            }
            items.push_back({ItemType::Number, fileName.substr(i, j - i)});
            i = j - 1;
        } else {
            items.push_back({ItemType::Letter, string(1, fileName[i])});
        }
    }
    return items;
}

int compareItems(const Item& a, const Item& b) {
    if (a.type == ItemType::Letter && b.type == ItemType::Letter) {
        return a.value.compare(b.value);
    }
    if (a.type == ItemType::Number && b.type == ItemType::Number) {
        return stoi(a.value) - stoi(b.value);
    }
    return a.type == ItemType::Number ? -1 : 1;
}

int compareFileNames(const vector<Item>& a, const vector<Item>& b) {
    for (size_t i = 0; i < min(a.size(), b.size()); ++i) {
        int cmp = compareItems(a[i], b[i]);
        if (cmp != 0) {
            return cmp;
        }
    }
    return a.size() - b.size();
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

    auto s0Items = parseFileName(s0);
    vector<pair<int, string>> results(n);
    for (int i = 0; i < n; ++i) {
        auto items = parseFileName(ss[i]);
        results[i] = {compareFileNames(s0Items, items), ss[i]};
    }

    sort(results.begin(), results.end());

    for (const auto& res : results) {
        if (res.first <= 0) {
            cout << "+\n";
        } else {
            cout << "-\n";
        }
    }

    return 0;
}
