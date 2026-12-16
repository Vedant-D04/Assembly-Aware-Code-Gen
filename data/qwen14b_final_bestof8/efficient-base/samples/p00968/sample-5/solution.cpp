#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Function to parse a string into items (letters and numbers)
vector<pair<bool, string>> parse(const string& s) {
    vector<pair<bool, string>> items;
    string current;
    bool isNumber = false;

    for (char c : s) {
        if (isdigit(c)) {
            if (!isNumber && !current.empty()) {
                items.emplace_back(false, current);
                current.clear();
            }
            isNumber = true;
            current += c;
        } else {
            if (isNumber && !current.empty()) {
                items.emplace_back(true, current);
                current.clear();
            }
            isNumber = false;
            current += c;
        }
    }

    if (!current.empty()) {
        items.emplace_back(isNumber, current);
    }

    return items;
}

// Comparator function to compare two parsed items
bool compareItems(const pair<bool, string>& a, const pair<bool, string>& b) {
    if (a.first != b.first) {
        return a.first < b.first; // Numbers before letters
    }
    if (a.first) {
        return stoi(a.second) < stoi(b.second); // Compare numeric values
    }
    return a.second < b.second; // Compare lexicographically
}

// Comparator function to compare two file names
bool compareFiles(const string& a, const string& b) {
    auto parsedA = parse(a);
    auto parsedB = parse(b);

    int i = 0, j = 0;
    while (i < parsedA.size() && j < parsedB.size()) {
        if (!compareItems(parsedA[i], parsedB[j])) {
            return false;
        }
        ++i;
        ++j;
    }

    return i == parsedA.size() || j < parsedB.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore();

    string s0;
    getline(cin, s0);

    vector<string> files(n);
    for (int i = 0; i < n; ++i) {
        getline(cin, files[i]);
    }

    for (const auto& file : files) {
        cout << (compareFiles(file, s0) ? '-' : '+') << '\n';
    }

    return 0;
}
