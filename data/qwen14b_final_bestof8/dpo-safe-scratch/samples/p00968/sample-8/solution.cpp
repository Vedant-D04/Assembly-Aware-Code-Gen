#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

int compareItems(const string &s1, int &i1, const string &s2, int &i2) {
    bool isNum1 = isDigit(s1[i1]);
    bool isNum2 = isDigit(s2[i2]);

    if (isNum1 && !isNum2) return -1;
    if (!isNum1 && isNum2) return 1;

    if (isNum1) {
        int num1 = 0, num2 = 0;
        while (i1 < s1.size() && isDigit(s1[i1])) {
            num1 = num1 * 10 + (s1[i1] - '0');
            ++i1;
        }
        while (i2 < s2.size() && isDigit(s2[i2])) {
            num2 = num2 * 10 + (s2[i2] - '0');
            ++i2;
        }
        if (num1 != num2) return num1 - num2;
    } else {
        while (i1 < s1.size() && !isDigit(s1[i1]) && i2 < s2.size() && !isDigit(s2[i2])) {
            if (s1[i1] != s2[i2]) return s1[i1] - s2[i2];
            ++i1;
            ++i2;
        }
    }
    return 0;
}

bool shouldComeBefore(const string &s1, const string &s2) {
    int i1 = 0, i2 = 0;
    while (i1 < s1.size() || i2 < s2.size()) {
        int cmp = compareItems(s1, i1, s2, i2);
        if (cmp != 0) return cmp < 0;
    }
    return false;
}

int main() {
    int n;
    cin >> n;
    vector<string> files(n + 1);
    for (int i = 0; i <= n; ++i) cin >> files[i];

    for (int i = 1; i <= n; ++i) {
        if (shouldComeBefore(files[i], files[0])) cout << "-\n";
        else cout << "+\n";
    }

    return 0;
}
