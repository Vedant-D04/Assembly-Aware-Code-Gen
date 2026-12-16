#include <bits/stdc++.h>
using namespace std;

int n;
string s[1003];

bool compare(const string &a, const string &b) {
    int i = 0, j = 0;
    while (true) {
        if (i == a.size()) return b.size() > i;
        if (j == b.size()) return false;

        if (isdigit(a[i]) && isdigit(b[j])) {
            int na = 0, nb = 0;
            while (i < a.size() && isdigit(a[i])) {
                na = (na << 3) + (na << 1) + (a[i++] - '0'); // equivalent to na * 10 + (a[i] - '0')
            }
            while (j < b.size() && isdigit(b[j])) {
                nb = (nb << 3) + (nb << 1) + (b[j++] - '0'); // equivalent to nb * 10 + (b[j] - '0')
            }
            if (na != nb) return na > nb;
        } else if (isdigit(a[i])) {
            return true;
        } else if (isdigit(b[j])) {
            return false;
        } else if (a[i] != b[j]) {
            return a[i] > b[j];
        }
        ++i, ++j;
    }
}

int main(){
    cin.tie(0); cout.tie(0);
    ios_base::sync_with_stdio(false);

    cin >> n;
    for(int i = 0; i <= n; ++i) cin >> s[i];

    for(int i = 0; i < n; ++i) {
        cout << (compare(s[0], s[i + 1]) ? '-' : '+') << '\n';
    }

    return 0;
}
