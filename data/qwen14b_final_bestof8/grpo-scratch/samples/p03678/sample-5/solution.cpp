#include <bits/stdc++.h>
using namespace std;

string f(const string &s) {
    int n = s.size();
    string even = s + s;
    for (int i = 0; i < n; ++i) {
        if (even.substr(i, n) == s) {
            return even;
        }
    }
    return "";
}

vector<long long> countOccurrences(const string &s, long long l, long long r) {
    int n = s.size();
    vector<long long> count(26, 0);
    for (int i = 0; i < n; ++i) {
        count[s[i] - 'a']++;
    }

    long long fullRepeats = (r - l + 1) / n;
    for (int i = 0; i < 26; ++i) {
        count[i] *= fullRepeats;
    }

    for (long long i = l - 1; i < min(r, l - 1 + n); ++i) {
        count[s[i % n] - 'a']++;
    }

    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    long long l, r;
    cin >> l >> r;

    string evenString = f(s);
    vector<long long> result = countOccurrences(evenString, l, r);

    for (int i = 0; i < 26; ++i) {
        cout << result[i];
        if (i < 25) {
            cout << " ";
        }
    }
    cout << "\n";

    return 0;
}
