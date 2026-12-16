#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    string s;
    cin >> n >> s;

    for (int si = 0; si < 2; ++si) {
        for (int ti = 0; ti < 2; ++ti) {
            string d(n, ' ');
            d[0] = '0' + si;
            d[1] = '0' + ti;
            bool valid = true;

            for (int i = 0; i < n; ++i) {
                int ni = (i + 1) % n;
                int nni = (i + 2) % n;
                d[nni] = char(d[i] ^ d[ni] ^ (s[ni] == 'x'));
                if (i == n - 1 && d[nni] != '0' + ti) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                string result(n, ' ');
                for (int i = 0; i < n; ++i) {
                    result[i] = (d[i] - '0') ? 'W' : 'S';
                }
                cout << result << '\n';
                return 0;
            }
        }
    }

    cout << -1 << '\n';
}
