#include <iostream>
#include <cmath>

using namespace std;

inline int numDigits(long n) {
    if (n < 10) return 1;
    if (n < 100) return 2;
    if (n < 1000) return 3;
    if (n < 10000) return 4;
    if (n < 100000) return 5;
    if (n < 1000000) return 6;
    if (n < 10000000) return 7;
    if (n < 100000000) return 8;
    if (n < 1000000000) return 9;
    return 10;
}

int main() {
    long n;
    cin >> n;

    long a = static_cast<long>(sqrt(n));
    long b = n / a;
    if (a * b != n) --a;

    int b_digits = numDigits(b);
    int c_digits = numDigits(n / b);

    if (b_digits > c_digits) cout << c_digits << '\n';
    else cout << b_digits << '\n';

    return 0;
}
