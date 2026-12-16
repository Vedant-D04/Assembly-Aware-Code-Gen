#include <bits/stdc++.h>
#define range(i, a, b) for(int i = (a); i < (b); i++)
#define rep(i, b) range(i, 0, b)
#define all(a) (a).begin(), (a).end()
#define INF (1 << 30)
using namespace std;

const int kN = 11000;
bool prime[kN];

void primeNumber() {
    memset(prime, 1, sizeof(prime));
    prime[0] = prime[1] = 0;
    for (int i = 2; i * i < kN; i++) {
        if (prime[i]) {
            for (int j = i * i; j < kN; j += i) {
                prime[j] = 0;
            }
        }
    }
}

int main() {
    primeNumber();
    vector<int> p;
    for (int i = 2; i < kN; i++) {
        if (prime[i]) {
            p.push_back(i);
        }
    }

    int n;
    while (cin >> n, n) {
        int ans = 0;
        int len = p.size();
        for (int i = 0; i < len; i++) {
            int sum = 0;
            for (int j = i; j < len && sum <= n; j++) {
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
