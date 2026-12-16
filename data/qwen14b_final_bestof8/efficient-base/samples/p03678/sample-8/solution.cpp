#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    ll l, r;
    cin >> S >> l >> r;

    int n = S.size();
    if (n % 2 != 0) {
        // This case should not happen as per the problem statement
        return 1;
    }

    string T = S.substr(0, n / 2);
    int m = T.size();

    vector<int> count(m, 0);
    for (char c : T) {
        count[c - 'a']++;
    }

    vector<vector<int>> prefix_sum(m + 1, vector<int>(26, 0));
    for (int i = 1; i <= m; ++i) {
        prefix_sum[i] = prefix_sum[i - 1];
        prefix_sum[i][T[i - 1] - 'a']++;
    }

    ll total_length = (r - l + 1);
    ll full_periods = total_length / m;
    ll remaining_length = total_length % m;

    vector<ll> result(26, 0);
    for (int i = 0; i < 26; ++i) {
        result[i] = full_periods * count[i];
    }

    if (remaining_length > 0) {
        for (int i = l % m; i < l % m + remaining_length; ++i) {
            if (i >= m) {
                i -= m;
            }
            result[S[i] - 'a']++;
        }
    }

    for (int i = 0; i < 26; ++i) {
        cout << result[i] << (i == 25 ? '\n' : ' ');
    }

    return 0;
}
