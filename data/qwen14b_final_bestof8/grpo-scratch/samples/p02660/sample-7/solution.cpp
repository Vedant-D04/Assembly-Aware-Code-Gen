#include <iostream>
#include <cmath>

using namespace std;

int maxOperations(long long N) {
    int count = 0;
    long long originalN = N;
    
    // Check for smallest prime factor 2
    while (N % 2 == 0) {
        N /= 2;
        count++;
    }
    
    // Check for odd factors from 3 onwards
    for (long long i = 3; i <= sqrt(N); i += 2) {
        while (N % i == 0) {
            N /= i;
            count++;
        }
    }
    
    // If N is still greater than 2, then it is a prime number
    if (N > 2) {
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
