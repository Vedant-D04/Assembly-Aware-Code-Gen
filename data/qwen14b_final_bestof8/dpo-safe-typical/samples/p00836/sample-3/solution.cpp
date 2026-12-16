#include <bits/stdc++.h>
#define range(i,a,b) for(int i = (a); i < (b); i++)
#define rep(i,b) range(i,0,b)
#define all(a) (a).begin(), (a).end()
#define INF (1 << 30)
using namespace std;

const int kN = 11000;

void primeNumber(int prime[kN], vector<int> &p) {
    rep(i, kN) prime[i] = -1;
    prime[0] = prime[1] = 0;
    rep(i, kN) {
        if (prime[i] != -1) continue;
        p.push_back(i);
        for (int j = i + i; j < kN; j += i) {
            prime[j] = i;
        }
    }
}

int main() {
    int prime[kN];
    vector<int> p;
    primeNumber(prime, p);

    int n;
    while (cin >> n, n) {
        int ans = 0;
        int len = p.size();
        for (int i = 0; i < len; i++) {
            int sum = 0;
            for (int j = i; j < len; j++) {
                sum += p[j];
                if (sum > n) break;
                if (sum == n) {
                    ans++;
                    break;
                }
            }
        }
        cout << ans << '\n';
    }
}
