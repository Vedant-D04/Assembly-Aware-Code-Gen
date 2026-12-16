#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    cin >> S;
    long long l, r;
    cin >> l >> r;

    int n = S.size();
    int half = n / 2;

    // Check if S is already an even string
    bool is_even = true;
    for (int i = 0; i < half; ++i) {
        if (S[i] != S[half + i]) {
            is_even = false;
            break;
        }
    }

    if (!is_even) {
        // If S is not even, compute f(S)
        string fS = S + S;
        S = fS;
        n *= 2;
        half = n / 2;
    }

    // Now S is guaranteed to be an even string
    // We need to find the frequency of each character in the range [l, r] of f^10^100(S)

    // Since f^k(S) = S for k >= 1, f^10^100(S) = S
    // Therefore, we just need to count the frequency of each character in the range [l, r] of S

    vector<int> freq(26, 0);
    for (long long i = l - 1; i <= min(r - 1, (long long)n - 1); ++i) {
        freq[S[i] - 'a']++;
    }

    for (int i = 0; i < 26; ++i) {
        cout << freq[i] << (i == 25 ? '\n' : ' ');
    }

    return 0;
}
