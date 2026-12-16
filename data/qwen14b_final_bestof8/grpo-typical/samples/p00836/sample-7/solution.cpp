#include <bits/stdc++.h>
#define range(i, a, b) for (int i = (a); i < (b); ++i)
#define rep(i, b) range(i, 0, b)
#define all(a) (a).begin(), (a).end()
#define INF (1 << 30)
using namespace std;

const int kN = 11000;

void primeNumber(bool prime[kN], vector<int> &p) {
    rep(i, kN) prime[i] = true;
    prime[0] = prime[1] = false;
    for (int i = 2; i * i < kN; ++i) {
        if (prime[i]) {
            for (int j = i * i; j < kN; j += i) {
                prime[j] = false;
            }
        }
    }
    for (int i = 2; i < kN; ++i) {
        if (prime[i]) {
            p.push_back(i);
        }
    }
}

int main() {
    bool prime[kN];
    vector<int> p;
    primeNumber(prime, p);

    int n;
    while (cin >> n, n) {
        int ans = 0;
        int sum = 0;
        int left = 0;
        for (int right = 0; right < p.size() && sum <= n; ++right) {
            sum += p[right];
            while (sum > n) {
                sum -= p[left++];
            }
            if (sum == n) {
                ans++;
            }
        }
        cout << ans << '\n';
    }
}
