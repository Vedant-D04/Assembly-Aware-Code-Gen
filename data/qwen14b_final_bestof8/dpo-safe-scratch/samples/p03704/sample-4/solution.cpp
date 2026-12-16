#include <iostream>
#include <string>
using namespace std;

long long rev(long long n) {
    long long reversed = 0;
    while (n > 0) {
        reversed = reversed * 10 + n % 10;
        n /= 10;
    }
    return reversed;
}

int main() {
    long long D;
    cin >> D;
    long long count = 0;
    
    // We limit the search space for N to be reasonable.
    // Since rev(N) = N + D, N must be less than 10^9 - D.
    for (long long N = 1; N <= 1000000000 - D; ++N) {
        if (rev(N) == N + D) {
            ++count;
        }
    }
    cout << count << endl;
    return 0;
}
