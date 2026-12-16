#include <bits/stdc++.h>

using namespace std;

int n;
string s[1003];

bool comp(const string& a, const string& b, int k) { // a > b
    if (b.length() == k) {
        return (a.length() > k);
    } else if (a.length() == k) return false;

    char ca = a[k];
    char cb = b[k];

    if ('0' <= cb && cb <= '9') {
        if ('0' <= ca && ca <= '9') {
            int na = 0, nb = 0, j = k;
            for (; '0' <= a[j] && a[j] <= '9'; ++j) na = na * 10 + (a[j] - '0');
            for (; '0' <= b[j] && b[j] <= '9'; ++j) nb = nb * 10 + (b[j] - '0');
            if (na > nb) return true;
            else if (na < nb) return false;
            else return comp(a, b, j);
        } else return true;
    } else if ('0' <= ca && ca <= '9') return false;
    else {
        if (ca > cb) return true;
        else if (ca < cb) return false;
    }
    return comp(a, b, k + 1);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n;
    for (int i = 0; i <= n; ++i) cin >> s[i];

    for (int i = 0; i < n; ++i) cout << (comp(s[0], s[i + 1], 0) ? '-' : '+') << '\n';

    return 0;
}
