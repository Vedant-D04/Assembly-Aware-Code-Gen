#include <bits/stdc++.h>
using namespace std;

bool isSubsequence(const string &a, const string &b) {
    int j = 0;
    for (int i = 0; i < a.size() && j < b.size(); ++i) {
        if (a[i] == b[j]) {
            ++j;
        }
    }
    return j == b.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    string s, t;
    cin >> s >> t;

    long long n = s.size();
    long long m = t.size();

    // Calculate the number of times we need to repeat 's' to possibly contain 't'
    long long repeat_times = (m + n - 1) / n; // Ceiling division

    // Check if 't' is a subsequence in the concatenated string
    string concatenated_s(repeat_times * n, ' ');
    for (long long i = 0; i < repeat_times; ++i) {
        copy(s.begin(), s.end(), concatenated_s.begin() + i * n);
    }

    if (isSubsequence(concatenated_s, t)) {
        cout << repeat_times * n << "\n";
    } else {
        cout << -1 << "\n";
    }

    return 0;
}
