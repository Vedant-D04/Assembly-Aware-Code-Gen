#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    auto is_prime = [](int n) {
        if (n <= 1) return false;
        if (n <= 3) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        for (int i = 5; i * i <= n; i += 6) {
            if (n % i == 0 || n % (i + 2) == 0) return false;
        }
        return true;
    };

    vector<int> primes;
    for (int i = 2; i <= 10000; ++i) {
        if (is_prime(i)) {
            primes.push_back(i);
        }
    }

    int n;
    while (cin >> n && n != 0) {
        int count = 0;
        int sum = 0;
        int j = 0;
        for (int i = 0; i < primes.size(); ++i) {
            while (sum > n) {
                sum -= primes[j++];
            }
            if (sum == n) {
                ++count;
            }
            sum += primes[i];
        }
        cout << count << '\n';
    }

    return 0;
}
