#include <iostream>
#include <cmath>
using namespace std;

int main() {
    long long N;
    cin >> N;
    
    // Find the smallest factor of N greater than or equal to sqrt(N)
    long long min_digits = 10; // Maximum possible digits for numbers <= 10^10
    for(long long i = static_cast<long long>(sqrt(N)); i >= 1; --i) {
        if(N % i == 0) {
            long long A = i;
            long long B = N / i;
            int digits_A = static_cast<int>(log10(A)) + 1;
            int digits_B = static_cast<int>(log10(B)) + 1;
            min_digits = min(min_digits, max(digits_A, digits_B));
        }
    }
    
    cout << min_digits << endl;
    return 0;
}
