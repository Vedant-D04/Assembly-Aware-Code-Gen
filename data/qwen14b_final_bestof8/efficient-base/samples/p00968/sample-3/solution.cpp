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
            return !isNumber; // Numbers before letters
        }
        if (isNumber) {
            return stol(value) < stol(other.value); // Compare numbers as integers
        }
        return value < other.value; // Compare letters lexicographically
    }
};

vector<Item> parseFileName(const string& fileName) {
    vector<Item> items;
    for (size_t i = 0; i < fileName.size(); ++i) {
        if (isdigit(fileName[i])) {
            size_t j = i;
            while (j < fileName.size() && isdigit(fileName[j])) {
                ++j;
            }
            items.emplace_back(true, fileName.substr(i, j - i));
            i = j - 1;
        } else {
            items.emplace_back(false, string(1, fileName[i]));
        }
    }
    return items;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore();

    string s0;
    getline(cin, s0);
    vector<Item> s0Items = parseFileName(s0);

    for (int i = 0; i < n; ++i) {
        string si;
        getline(cin, si);
        vector<Item> siItems = parseFileName(si);

        int cmp = 0;
        for (size_t j = 0; j < min(s0Items.size(), siItems.size()); ++j) {
            if (s0Items[j] < siItems[j]) {
                cmp = -1;
                break;
            } else if (siItems[j] < s0Items[j]) {
                cmp = 1;
                break;
            }
        }

        if (cmp == 0) {
            cmp = s0Items.size() < siItems.size() ? -1 : 1;
        }

        cout << (cmp <= 0 ? '-' : '+') << '\n';
    }

    return 0;
}
