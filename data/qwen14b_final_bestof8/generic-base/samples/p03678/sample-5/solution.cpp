#include <bits/stdc++.h>
using namespace std;

string f(const string &s) {
    int n = s.size();
    for (int i = 0; i < n; ++i) {
        if (s.substr(i, n - i) == s.substr(0, n - i)) {
            return s + s.substr(0, i);
        }
    }
    return s;
}

int main() {
    string S;
    cin >> S;
    long long l, r;
    cin >> l >> r;

    // Find the smallest period of the string
    int n = S.size();
    int period = n;
    for (int i = 1; i <= n / 2; ++i) {
        if (n % i == 0 && S.substr(0, n - i) == S.substr(i)) {
            period = i;
            break;
        }
    }

    // Calculate the effective range in the repeated pattern
    long long left = (l - 1) % period;
    long long right = (r - 1) % period;
    long long full_cycles = (r - l) / period;
    long long extra_chars = (r - l) % period;

    // Count occurrences in the effective range
    vector<int> count(26, 0);
    for (int i = left; i <= min(right, period - 1); ++i) {
        count[S[i] - 'a']++;
    }
    if (right < left) {
        for (int i = 0; i <= right; ++i) {
            count[S[i] - 'a']++;
        }
    }

    // Adjust counts based on full cycles
    for (int i = 0; i < 26; ++i) {
        count[i] += full_cycles * (count[i] * period / n);
    }

    // Output the result
    for (int i = 0; i < 26; ++i) {
        cout << count[i] << (i == 25 ? '\n' : ' ');
    }

    return 0;
}
