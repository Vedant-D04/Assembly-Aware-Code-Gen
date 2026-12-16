#include <bits/stdc++.h>
using namespace std;

bool isPrime[65536];
vector<int> primes;

void sieve() {
    memset(isPrime, true, sizeof(isPrime));
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= 65535; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= 65535; j += i) {
                isPrime[j] = false;
            }
        }
    }
    for (int i = 2; i <= 65535; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    sieve();
    int n;
    while (cin >> n && n != 0) {
        int count = 0;
        int left = 0, right = primes.size() - 1;
        while (left <= right) {
            if (primes[left] + primes[right] == n) {
                ++count;
                ++left;
                --right;
            } else if (primes[left] + primes[right] < n) {
                ++left;
            } else {
                --right;
            }
        }
        cout << count << '\n';
    }
    return 0;
}
