#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    ll len_s = s.size();
    ll len_t = t.size();

    // If t is longer than s repeated 10^100 times, it's impossible
    if (len_t > 100 * len_s) {
        cout << -1 << '\n';
        return 0;
    }

    // Find the minimum i such that t is a subsequence of s repeated i times
    ll i = 1;
    ll pos_t = 0;

    while (pos_t < len_t) {
        bool found = false;
        for (char c : s) {
            if (c == t[pos_t]) {
                ++pos_t;
                found = true;
                break;
            }
        }
        if (!found) {
            break;
        }
        ++i;
    }

    if (pos_t == len_t) {
        cout << i - 1 << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}
