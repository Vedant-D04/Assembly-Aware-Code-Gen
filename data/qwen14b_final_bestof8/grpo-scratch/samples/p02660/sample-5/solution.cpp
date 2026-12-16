#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

long long maxOperations(long long N) {
    if (N == 1) return 0;
    
    long long count = 0;
    long long n = N;
    
    // Check for smallest prime factor 2
    while (n % 2 == 0) {
        n /= 2;
        count++;
    }
    
    // Check for other prime factors starting from 3
    for (long long i = 3; i <= sqrt(n); i += 2) {
        long long primePower = 1;
        while (n % i == 0) {
            n /= i;
            primePower *= i;
        }
        if (primePower > 1) {
            count++;
        }
    }
    
    // If n is still greater than 2, then it is a prime number
    if (n > 2) {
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
