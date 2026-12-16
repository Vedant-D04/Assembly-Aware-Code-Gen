#include <bits/stdc++.h>
using namespace std;

bool isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

vector<int> generatePrimes(int maxVal) {
    vector<int> primes;
    for (int i = 2; i <= maxVal; ++i) {
        if (isPrime(i)) {
            primes.push_back(i);
        }
    }
    return primes;
}

int countConsecutivePrimeSums(int num, const vector<int>& primes) {
    int count = 0;
    int n = primes.size();
    for (int start = 0; start < n; ++start) {
        int sum = 0;
        for (int end = start; end < n; ++end) {
            sum += primes[end];
            if (sum == num) {
                ++count;
            } else if (sum > num) {
                break;
            }
        }
    }
    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int maxVal = 10000;
    vector<int> primes = generatePrimes(maxVal);

    int num;
    while (cin >> num && num != 0) {
        cout << countConsecutivePrimeSums(num, primes) << '\n';
    }

    return 0;
}
