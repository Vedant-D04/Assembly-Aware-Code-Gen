#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long long N;
    cin >> N;
    
    if (N == 1) {
        cout << 0 << endl;
        return 0;
    }
    
    int count = 0;
    long long original_N = N;
    
    // Check for each prime factor starting from 2
    for (long long p = 2; p * p <= N; ++p) {
        if (original_N % p == 0) {
            int e = 0;
            while (N % p == 0) {
                N /= p;
                ++e;
            }
            count += e;
        }
    }
    
    // If N is still greater than 1, then it is a prime number itself
    if (N > 1) {
        ++count;
    }
    
    cout << count << endl;
    
    return 0;
}
