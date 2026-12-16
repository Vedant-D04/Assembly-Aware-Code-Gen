#include <bits/stdc++.h>
using namespace std;

const int kN = 11000;

void primeNumber(bool prime[kN], vector<int> &p) {
    for (int i = 2; i < kN; ++i) prime[i] = true;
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
        int m = p.size();
        for (int i = 0; i < m; ++i) {
            int sum = 0;
            for (int j = i; j < m && p[j] <= n; ++j) {
                sum += p[j];
                if (sum == n) {
                    ++ans;
                    break;
                } else if (sum > n) {
                    break;
                }
            }
        }
        cout << ans << '\n';
    }
}
