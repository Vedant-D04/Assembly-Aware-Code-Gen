#include <iostream>
#include <cmath>
#include <string>

using namespace std;

int main() {
    long long N;
    cin >> N;

    long long min_digits = 10; // Initialize with a large number

    for (long long i = 1; i <= sqrt(N); ++i) {
        if (N % i == 0) {
            long long A = i;
            long long B = N / i;
            int digits_A = to_string(A).length();
            int digits_B = to_string(B).length();
            min_digits = min(min_digits, max(digits_A, digits_B));
        }
    }

    cout << min_digits << endl;
    return 0;
}
