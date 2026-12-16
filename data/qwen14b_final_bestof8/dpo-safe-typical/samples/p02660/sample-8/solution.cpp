#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// Function to perform prime factorization and count the maximum operations
int max_operations(ll n) {
    int cnt = 0;
    for (ll i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            int exp = 0;
            while (n % i == 0) {
                n /= i;
                exp++;
            }
            int k = 1;
            while (k <= exp) {
                cnt++;
                exp -= k;
                k++;
            }
        }
    }
    if (n > 1) {
        cnt++;
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll N;
    cin >> N;
    cout << max_operations(N) << '\n';
    return 0;
}
