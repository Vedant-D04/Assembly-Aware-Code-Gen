#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

bool is_subsequence(const string& s, const string& t, ll pos) {
    int j = 0;
    for (int i = 0; i < pos && j < t.size(); ++i) {
        if (s[i % s.size()] == t[j]) {
            ++j;
        }
    }
    return j == t.size();
}

ll min_length(const string& s, const string& t) {
    ll l = 1, r = 1e18;
    while (l < r) {
        ll mid = l + (r - l) / 2;
        if (is_subsequence(s, t, mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    return l;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string s, t;
    cin >> s >> t;
    
    ll result = min_length(s, t);
    if (result > 1e10) {
        cout << -1 << '\n';
    } else {
        cout << result << '\n';
    }
    
    return 0;
}
