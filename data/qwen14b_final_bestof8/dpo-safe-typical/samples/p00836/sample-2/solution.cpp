#include<bits/stdc++.h>
using namespace std;

const int kN = 11000;

vector<int> generatePrimes() {
    vector<bool> isPrime(kN, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i < kN; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j < kN; j += i) {
                isPrime[j] = false;
            }
        }
    }
    vector<int> primes;
    for (int i = 2; i < kN; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
        }
    }
    return primes;
}

int countRepresentations(const vector<int>& primes, int n) {
    int left = 0, right = 0;
    int sum = 0;
    int count = 0;
    
    while (right < primes.size()) {
        sum += primes[right++];
        while (sum > n) {
            sum -= primes[left++];
        }
        if (sum == n) {
            count++;
        }
    }
    return count;
}

int main() {
    vector<int> primes = generatePrimes();
    
    int n;
    while (cin >> n && n > 0) {
        cout << countRepresentations(primes, n) << '\n';
    }
    return 0;
}
