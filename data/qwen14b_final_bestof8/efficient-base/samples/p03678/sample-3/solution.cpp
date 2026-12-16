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

    // The pattern repeats every 2*half characters
    ll period = 2 * half;

    // Calculate the effective range [start, end] within one period
    ll start = (l - 1) % period;
    ll end = (r - 1) % period;

    // If start > end, it means the range spans across two periods
    if (start > end) {
        end += period;
    }

    // Count occurrences in one period
    vector<int> count(26, 0);
    for (ll i = start; i <= end; ++i) {
        count[S[i] - 'a']++;
    }

    // Calculate the number of full periods in the range [l, r]
    ll full_periods = (r - l + 1) / period;

    // Multiply counts by the number of full periods
    for (int i = 0; i < 26; ++i) {
        count[i] *= full_periods;
    }

    // Add counts for the partial period at the beginning
    for (ll i = start; i <= min(end, static_cast<ll>(period - 1)); ++i) {
        count[S[i] - 'a']++;
    }

    // Add counts for the partial period at the end
    if (end >= period) {
        for (ll i = 0; i <= end - period; ++i) {
            count[S[i] - 'a']++;
        }
    }

    // Output the result
    for (int i = 0; i < 26; ++i) {
        cout << count[i];
        if (i < 25) cout << " ";
    }
    cout << "\n";

    return 0;
}
