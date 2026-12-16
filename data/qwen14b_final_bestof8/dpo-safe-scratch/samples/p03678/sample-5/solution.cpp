#include <bits/stdc++.h>
using namespace std;

string S;
int l, r;

// Function to compute the minimum period of the string S
long long min_period() {
    int n = S.size();
    vector<int> z(n);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i <= r)
            z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && S[z[i]] == S[i + z[i]])
            ++z[i];
        if (i + z[i] - 1 > r)
            l = i, r = i + z[i] - 1;
    }
    for (int i = 1; i < n; ++i)
        if (z[i] + i == n)
            return i;
    return n;
}

int main(){
    cin >> S >> l >> r;
    long long p = min_period(), n = S.size();

    // Compute the counts of each character in the period
    vector<int> count(26, 0);
    for (char c : S)
        count[c - 'a']++;

    // Compute the counts of each character in f^{10^100}(S) for the range [l, r]
    long long left = (l - 1) / p, right = r / p;
    vector<int> result(26, 0);
    if (left < right) {
        // Characters fully covered by multiple periods
        for (int i = 0; i < 26; ++i)
            result[i] = count[i] * (right - left - 1);
        // Characters in the left partial period
        for (int i = 0; i < (l - 1) % p; ++i)
            if (S[i] == S[(l - 1) % p])
                result[S[i] - 'a']++;
        // Characters in the right partial period
        for (int i = 0; i < r % p; ++i)
            if (S[i] == S[r % p])
                result[S[i] - 'a']++;
    } else {
        // Characters in the single period
        for (int i = (l - 1) % p; i < r % p; ++i)
            if (S[i] == S[r % p])
                result[S[i] - 'a']++;
    }

    // Output the result
    for (int i = 0; i < 26; ++i)
        cout << result[i] << (i < 25 ? " " : "\n");
}
