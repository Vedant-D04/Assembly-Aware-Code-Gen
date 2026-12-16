#include <bits/stdc++.h>

using namespace std;

int n;
vector<string> s;

struct Item {
    bool is_number;
    string value;
};

vector<Item> parse(const string& str) {
    vector<Item> items;
    for (size_t i = 0; i < str.size(); ++i) {
        if (isdigit(str[i])) {
            size_t j = i;
            while (j < str.size() && isdigit(str[j])) ++j;
            items.push_back({true, str.substr(i, j - i)});
            i = j - 1;
        } else {
            items.push_back({false, str.substr(i, 1)});
        }
    }
    return items;
}

bool compare(const vector<Item>& a, const vector<Item>& b) {
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i].is_number != b[j].is_number) {
            return a[i].is_number;
        }
        if (a[i].is_number) {
            if (a[i].value.size() != b[j].value.size()) {
                return a[i].value.size() > b[j].value.size();
            }
            if (a[i].value > b[j].value) {
                return true;
            }
            if (a[i].value < b[j].value) {
                return false;
            }
        } else {
            if (a[i].value > b[j].value) {
                return true;
            }
            if (a[i].value < b[j].value) {
                return false;
            }
        }
        ++i;
        ++j;
    }
    return i >= a.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    s.resize(n + 1);
    for (int i = 0; i <= n; ++i) {
        cin >> s[i];
    }

    vector<vector<Item>> parsed;
    for (const auto& str : s) {
        parsed.push_back(parse(str));
    }

    for (int i = 1; i <= n; ++i) {
        cout << (compare(parsed[i], parsed[0]) ? '-' : '+') << '\n';
    }

    return 0;
}
