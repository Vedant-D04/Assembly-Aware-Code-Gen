#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ll N;
    cin >> N;

    int cnt = 0;
    ll n = 2;
    while (n * n <= N) {
        if (N % n == 0) {
            int e = 0;
            while (N % n == 0) {
                ++e;
                N /= n;
            }
            int k = 1;
            while (k <= e) {
                cnt++;
                e -= k;
                k++;
            }
        }
        n++;
    }
    if (N > 1) cnt++; // If N is still greater than 1, it is a prime number itself.

    cout << cnt << '\n';
    return 0;
}
