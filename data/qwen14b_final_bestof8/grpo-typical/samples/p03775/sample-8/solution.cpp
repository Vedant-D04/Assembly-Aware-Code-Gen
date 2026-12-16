#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long n;
    cin >> n;

    long double d_n = (long double)n;
    long double a = sqrt(n);
    long b = (long)a;
    long c;

    // Find the smallest factor pair (b, c) such that b * c = n
    for (int i = 1; i <= b; ++i) {
        if (n % i == 0) {
            b = i;
            c = n / i;
            break;
        }
    }

    // Calculate the number of digits using logarithm
    int b_digits = floor(log10(b)) + 1;
    int c_digits = floor(log10(c)) + 1;

    if (b_digits > c_digits) {
        cout << b_digits << '\n';
    } else {
        cout << c_digits << '\n';
    }

    return 0;
}
