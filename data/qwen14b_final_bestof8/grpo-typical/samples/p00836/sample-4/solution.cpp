#include <bits/stdc++.h>
#define range(i, a, b) for (int i = (a); i < (b); ++i)
#define rep(i, b) range(i, 0, b)
#define all(a) (a).begin(), (a).end()
using namespace std;

const int kN = 11000;

void generatePrimes(bool prime[kN], int p[kN], int& pSize) {
    rep(i, kN) prime[i] = true;
    prime[0] = prime[1] = false;
    for (int i = 2; i < kN; ++i) {
        if (prime[i]) {
            p[pSize++] = i;
            for (int j = i * i; j < kN; j += i) {
                prime[j] = false;
            }
        }
    }
}

int main() {
    bool prime[kN];
    int p[kN];
    int pSize = 0;
    generatePrimes(prime, p, pSize);

    int n;
    while (cin >> n && n) {
        int ans = 0;
        rep(i, pSize) {
            int sum = 0;
            rep(j, pSize) {
                if (p[j] > n) break;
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
