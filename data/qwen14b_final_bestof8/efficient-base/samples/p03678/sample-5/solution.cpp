#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 2e5 + 5;
char S[MAXN];
int n;

// Function to calculate the length of the repeating pattern in f(S)
ll get_period() {
    for (int i = 1; i <= n / 2; ++i) {
        if (n % i == 0 && !memcmp(S, S + i, n - i)) {
            return i;
        }
    }
    return n;
}

// Function to count occurrences of each character in the range [l, r]
void count_occurrences(int l, int r, const vector<int>& freq) {
    int total_len = r - l + 1;
    int period = get_period();
    int full_periods = total_len / period;
    int remaining_chars = total_len % period;

    vector<int> result(26, 0);

    // Count occurrences in full periods
    for (int i = 0; i < 26; ++i) {
        result[i] += full_periods * freq[i];
    }

    // Count occurrences in the remaining part
    for (int i = 0; i < remaining_chars; ++i) {
        int idx = (l - 1 + i) % period;
        result[S[idx] - 'a']++;
    }

    // Print the result
    for (int i = 0; i < 26; ++i) {
        cout << result[i] << " ";
    }
    cout << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read input
    cin.getline(S, MAXN);
    n = strlen(S);
    ll l, r;
    cin >> l >> r;

    // Calculate frequency of each character in the original string
    vector<int> freq(26, 0);
    for (int i = 0; i < n; ++i) {
        freq[S[i] - 'a']++;
    }

    // Count occurrences in f^10^100(S)
    count_occurrences(l, r, freq);

    return 0;
}
