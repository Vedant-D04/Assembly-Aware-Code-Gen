#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to calculate the number of divisors of a number
long long countDivisors(long long n) {
    long long count = 0;
    for (long long i = 1; i <= sqrt(n); ++i) {
        if (n % i == 0) {
            // If divisors are equal, count only once
            if (n / i == i) {
                count++;
            } else {
                count += 2;
            }
        }
    }
    return count;
}

int main() {
    long long L;
    while (cin >> L) {
        if (L == 0) break;
        // The number of pairs (a, b) such that LCM(a, b) = L is equal to the number of divisors of L
        cout << countDivisors(L) << endl;
    }
    return 0;
}
