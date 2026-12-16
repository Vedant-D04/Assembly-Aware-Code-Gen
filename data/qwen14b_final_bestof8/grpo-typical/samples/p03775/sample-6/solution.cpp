#include <iostream>

using namespace std;

int main() {
    long n;
    cin >> n;

    long b = 0;
    for (long i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            b = i;
        }
    }
    long c = n / b;

    int b_digits = 1;
    while ((b >>= 1) != 0) {
        ++b_digits;
    }

    int c_digits = 1;
    while ((c >>= 1) != 0) {
        ++c_digits;
    }

    if (b_digits > c_digits) {
        cout << c_digits << '\n';
    } else {
        cout << b_digits << '\n';
    }
    return 0;
}
