#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

bool is_prime(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; i <= sqrt(n); i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

int count_consecutive_prime_sums(int n) {
    vector<int> primes;
    for (int i = 2; i <= n; ++i) {
        if (is_prime(i)) {
            primes.push_back(i);
        }
    }

    int count = 0;
    int size = primes.size();
    for (int start = 0; start < size; ++start) {
        int sum = 0;
        for (int end = start; end < size; ++end) {
            sum += primes[end];
            if (sum == n) {
                ++count;
            } else if (sum > n) {
                break;
            }
        }
    }
    return count;
}

int main() {
    int n;
    while (cin >> n && n != 0) {
        cout << count_consecutive_prime_sums(n) << endl;
    }
    return 0;
}
