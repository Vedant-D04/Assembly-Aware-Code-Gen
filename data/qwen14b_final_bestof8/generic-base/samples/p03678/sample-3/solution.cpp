#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    cin >> S;
    ll l, r;
    cin >> l >> r;

    int n = S.size();
    int half = n / 2;

    // Check if S is already an even string
    bool is_even = true;
    for (int i = 0; i < half; ++i) {
        if (S[i] != S[i + half]) {
            is_even = false;
            break;
        }
    }

    if (!is_even) {
        // If S is not even, then f(S) = S + S
        S += S;
        n *= 2;
        half = n / 2;
    }

    // Now S is an even string
    // We need to find the number of occurrences of each letter from l to r in f^10^100(S)

    // Since f^k(S) for k >= 1 is just S repeated (2^k) times
    // We need to find the effective range in S after repeating it enough times

    // Calculate the effective range
    ll len = r - l + 1;
    ll repeat = len / n;
    ll extra = len % n;

    // Count occurrences in S
    vector<int> count(26, 0);
    for (char c : S) {
        count[c - 'a']++;
    }

    // Multiply by repeat
    for (int i = 0; i < 26; ++i) {
        count[i] *= repeat;
    }

    // Count occurrences in the extra part
    vector<int> extra_count(26, 0);
    for (ll i = 0; i < extra; ++i) {
        extra_count[S[i] - 'a']++;
    }

    // Add extra count to the total count
    for (int i = 0; i < 26; ++i) {
        count[i] += extra_count[i];
    }

    // Print the result
    for (int i = 0; i < 26; ++i) {
        cout << count[i] << (i == 25 ? '\n' : ' ');
    }

    return 0;
}
