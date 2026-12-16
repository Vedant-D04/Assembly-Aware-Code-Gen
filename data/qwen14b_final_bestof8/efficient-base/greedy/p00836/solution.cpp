#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

bool is_prime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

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
        int left = 0;
        for (int right = 0; right < primes.size(); ++right) {
            sum += primes[right];
            while (sum > n) {
                sum -= primes[left++];
            }
            if (sum == n) {
                ++count;
            }
        }
        cout << count << '\n';
    }

    return 0;
}
