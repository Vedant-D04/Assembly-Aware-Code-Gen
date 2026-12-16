#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int n;
string s[1003];

bool comp(const string& a, const string& b, int k) {
    while (k < a.size() && k < b.size()) {
        if ('0' <= a[k] && a[k] <= '9') {
            if ('0' <= b[k] && b[k] <= '9') {
                ll na = 0, nb = 0;
                int ka = k, kb = k;
                while (ka < a.size() && '0' <= a[ka] && a[ka] <= '9')
                    na = na * 10 + (a[ka++] - '0');
                while (kb < b.size() && '0' <= b[kb] && b[kb] <= '9')
                    nb = nb * 10 + (b[kb++] - '0');
                if (na > nb) return true;
                if (na < nb) return false;
                k = max(ka, kb);
            } else {
                return true;
            }
        } else if ('0' <= b[k] && b[k] <= '9') {
            return false;
        } else {
            if (a[k] > b[k]) return true;
            if (a[k] < b[k]) return false;
        }
        ++k;
    }
    return a.size() > b.size();
}

int main() {
    cin.tie(0); cout.tie(0);
    ios_base::sync_with_stdio(false);

    cin >> n;
    for (int i = 0; i <= n; ++i) cin >> s[i];

    for (int i = 0; i < n; ++i) {
        cout << (comp(s[0], s[i + 1], 0) ? '-' : '+') << '\n';
    }

    return 0;
}
