#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

long long maxOperations(long long N) {
    long long result = 0;
    // Check for the smallest prime factor 2
    while (N % 2 == 0) {
        N /= 2;
        result++;
    }
    // Check for other prime factors from 3 onwards
    for (long long i = 3; i <= sqrt(N); i += 2) {
        while (N % i == 0) {
            N /= i;
            result++;
        }
    }
    // If N is still greater than 2, then it must be a prime number
    if (N > 2) {
        result++;
    }
    return result;
}

int main() {
    long long N;
    cin >> N;
    cout << maxOperations(N) << endl;
    return 0;
}
