#include <bits/stdc++.h>
using namespace std;

const int MAX_FILES = 1003;
string files[MAX_FILES];

inline bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

inline int parseNumber(const string& s, int& i) {
    int num = 0;
    while (i < s.size() && isDigit(s[i])) {
        num = num * 10 + (s[i] - '0');
        ++i;
    }
    return num;
}

bool compareFiles(const string& a, const string& b) {
    int i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (isDigit(a[i]) && isDigit(b[j])) {
            int numA = parseNumber(a, i);
            int numB = parseNumber(b, j);
            if (numA != numB) return numA > numB;
        } else if (isDigit(a[i])) {
            return true;
        } else if (isDigit(b[j])) {
            return false;
        } else {
            if (a[i] != b[j]) return a[i] > b[j];
            ++i;
            ++j;
        }
    }
    return a.size() > b.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    for (int i = 0; i <= n; ++i) {
        cin >> files[i];
    }
    
    for (int i = 0; i < n; ++i) {
        cout << (compareFiles(files[0], files[i + 1]) ? '-' : '+') << '\n';
    }
    
    return 0;
}
