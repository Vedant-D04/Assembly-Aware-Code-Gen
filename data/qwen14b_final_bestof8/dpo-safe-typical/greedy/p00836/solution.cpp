#include <bits/stdc++.h>
#define range(i,a,b) for(int i = (a); i < (b); i++)
#define rep(i,b) range(i,0,b)
#define all(a) (a).begin(), (a).end()
#define debug(x) cout << "debug " << x << '\n';
#define INF (1 << 30)
using namespace std;

const int kN = 11000;

bool prime[kN];
int p[kN];
int pCount = 0;

void primeNumber() {
    rep(i, kN) prime[i] = true;
    prime[0] = prime[1] = false;
    rep(i, kN) {
        if (prime[i]) {
            p[pCount++] = i;
            for (int j = i + i; j < kN; j += i) {
                prime[j] = false;
            }
        }
    }
}

int main() {
    primeNumber();

    int n;
    while (cin >> n, n) {
        int ans = 0;
        for (int i = 0; i < pCount && p[i] <= n; i++) {
            int sum = 0;
            for (int j = i; j < pCount && p[j] <= n; j++) {
                sum += p[j];
                if (sum == n) {
                    ans++;
                    break;
                }
            }
        }
        cout << ans << '\n';
    }
}
