#include <bits/stdc++.h>
#define range(i,a,b) for(int i = (a); i < (b); i++)
#define rep(i,b) range(i,0,b)
#define all(a) (a).begin(), (a).end()
#define debug(x) cout << "debug " << x << '\n';
#define INF (1 << 30)
using namespace std;

const int kN = 11000;

int p[kN];

void primeNumber() {
    bool prime[kN];
    rep(i, kN) prime[i] = true;
    prime[0] = prime[1] = false;
    rep(i, kN) {
        if (prime[i]) {
            p[i] = i;
            for (int j = i * i; j < kN; j += i) {
                prime[j] = false;
            }
        } else {
            p[i] = 0;
        }
    }
}

int main() {
    primeNumber();

    int n;
    while (cin >> n, n) {
        int ans = 0;
        for (int i = 0; p[i] > 0 && p[i] <= n; i++) {
            int sum = 0;
            for (int j = i, k = i; p[j] > 0; j++) {
                sum += p[j];
                if (sum > n) break;
                if (sum == n) {
                    ans++;
                    break;
                }
                if (j + 1 < kN && p[j + 1] > 0) {
                    sum += p[j + 1];
                    if (sum > n) break;
                    if (sum == n) {
                        ans++;
                        break;
                    }
                }
                if (j + 2 < kN && p[j + 2] > 0) {
                    sum += p[j + 2];
                    if (sum > n) break;
                    if (sum == n) {
                        ans++;
                        break;
                    }
                }
                if (j + 3 < kN && p[j + 3] > 0) {
                    sum += p[j + 3];
                    if (sum > n) break;
                    if (sum == n) {
                        ans++;
                        break;
                    }
                }
            }
        }
        cout << ans << '\n';
    }
}
