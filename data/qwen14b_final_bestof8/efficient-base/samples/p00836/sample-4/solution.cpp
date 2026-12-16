#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

vector<int> generatePrimes(int max) {
    vector<bool> isPrime(max + 1, true);
    vector<int> primes;
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i <= max; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= max; j += i) {
                isPrime[j] = false;
            }
        }
    }
    return primes;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    const int MAX = 10000;
    vector<int> primes = generatePrimes(MAX);
    vector<int> prefixSum(primes.size() + 1, 0);

    for (int i = 0; i < primes.size(); ++i) {
        prefixSum[i + 1] = prefixSum[i] + primes[i];
    }

    while (cin >> n && n != 0) {
        int count = 0;
        for (int start = 0; start < primes.size(); ++start) {
            if (primes[start] > n) break;
            for (int end = start; end < primes.size(); ++end) {
                int sum = prefixSum[end + 1] - prefixSum[start];
                if (sum == n) {
                    ++count;
                } else if (sum > n) {
                    break;
                }
            }
        }
        cout << count << '\n';
    }

    return 0;
}
