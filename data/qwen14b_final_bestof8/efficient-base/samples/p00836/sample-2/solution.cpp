#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

vector<int> generatePrimes(int maxVal) {
    vector<bool> isPrime(maxVal + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i <= sqrt(maxVal); ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= maxVal; j += i) {
                isPrime[j] = false;
            }
        }
    }
    vector<int> primes;
    for (int i = 2; i <= maxVal; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
        }
    }
    return primes;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAX_VAL = 10000;
    vector<int> primes = generatePrimes(MAX_VAL);

    int n;
    while (cin >> n && n != 0) {
        int count = 0;
        int sum = 0;
        int start = 0;
        for (int end = 0; end < primes.size(); ++end) {
            sum += primes[end];
            while (sum > n) {
                sum -= primes[start++];
            }
            if (sum == n) {
                ++count;
            }
        }
        cout << count << '\n';
    }

    return 0;
}
