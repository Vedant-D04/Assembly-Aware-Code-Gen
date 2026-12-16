#include <bits/stdc++.h>
#define range(i,a,b) for(int i = (a); i < (b); i++)
#define rep(i,b) range(i,0,b)
#define all(a) (a).begin(), (a).end()
#define debug(x) cout << "debug " << x << '\n';
#define INF (1 << 30)
using namespace std;

const int kN = 11000;

void primeNumber(bool prime[kN], int* p, int& pSize) {
    rep(i, kN) prime[i] = true;
    prime[0] = prime[1] = false;
    rep(i, kN) {
        if (prime[i]) {
            p[pSize++] = i;
            for (int j = i + i; j < kN; j += i) {
                prime[j] = false;
            }
        }
    }
}

int main() {
    bool prime[kN];
    int p[kN];
    int pSize = 0;
    primeNumber(prime, p, pSize);

    int n;
    while (cin >> n, n) {
        int ans = 0;
        for (int i = 0; i < pSize && p[i] <= n; i++) {
            int sum = 0;
            for (int j = i; j < pSize && p[j] <= n; j++) {
                sum += p[j];
                if (sum == n) {
                    ans++;
                    break;
                } else if (sum > n) {
                    break;
                }
            }
        }
        cout << ans << '\n';
    }
}
