#include <bits/stdc++.h>
using namespace std;

bool isPrime(int num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    for (int i = 3; i * i <= num; i += 2) {
        if (num % i == 0) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    while (cin >> N) {
        vector<bool> primes(N + 1);
        for (int i = 1; i <= N; ++i) {
            primes[i] = isPrime(i);
        }

        int count = 0;
        for (int i = 1, j = N; i < j; ++i, --j) {
            if (primes[i] && primes[j]) {
                ++count;
            }
        }

        cout << count << "\n";
    }

    return 0;
}
