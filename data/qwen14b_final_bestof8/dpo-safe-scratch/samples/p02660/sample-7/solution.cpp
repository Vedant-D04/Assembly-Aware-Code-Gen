#include <iostream>
#include <cmath>

using namespace std;

int maxOperations(long long N) {
    int count = 0;
    long long originalN = N;
    
    // Check for smallest prime factor first
    if (N % 2 == 0) {
        long long power = 2;
        while (originalN % power == 0) {
            count++;
            power *= 2;
        }
    }
    
    // Check for odd factors from 3 onwards
    for (long long i = 3; i <= sqrt(N); i += 2) {
        if (N % i == 0) {
            long long power = i;
            while (originalN % power == 0) {
                count++;
                power *= i;
            }
        }
    }
    
    // If N is still greater than 1, then it's a prime number itself
    if (N > 1) {
        count++;
    }
    
    return count;
}

int main() {
    long long N;
    cin >> N;
    cout << maxOperations(N) << endl;
    return 0;
}
