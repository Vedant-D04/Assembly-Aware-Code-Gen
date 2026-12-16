#include <bits/stdc++.h>

using namespace std;

using ll = long long;

inline bool comp(const string& a, const string& b, int k) {
    if (b.length() == k) {
        return a.length() > k;
    } else if (a.length() == k) {
        return false;
    }

    if ('0' <= b[k] && b[k] <= '9') {
        if ('0' <= a[k] && a[k] <= '9') {
            int na = 0, nb = 0, j = k;
            while ('0' <= a[j] && a[j] <= '9') {
                na = na * 10 + (a[j] - '0');
                ++j;
            }
            while ('0' <= b[j] && b[j] <= '9') {
                nb = nb * 10 + (b[j] - '0');
                ++j;
            }
            if (na > nb) return true;
            if (na < nb) return false;
            return comp(a, b, j);
        } else return true;
    } else if ('0' <= a[k] && a[k] <= '9') {
        return false;
    } else {
        if (a[k] > b[k]) return true;
        if (a[k] < b[k]) return false;
    }
    return comp(a, b, k + 1);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n;
    cin >> n;
    vector<string> s(n + 1);
    for (int i = 0; i <= n; ++i) {
        cin >> s[i];
    }

    for (int i = 0; i < n; ++i) {
        cout << (comp(s[0], s[i + 1], 0) ? '-' : '+') << '\n';
    }

    return 0;
}
