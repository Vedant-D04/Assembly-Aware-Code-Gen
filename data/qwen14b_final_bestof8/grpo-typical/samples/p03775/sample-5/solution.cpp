#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long n;
    cin >> n;

    long a = static_cast<long>(sqrt(n));
    long b = n / a;
    if (a * b != n) {
        a--;
        b = n / a;
    }

    int num_digits(long x) {
        return x == 0 ? 1 : static_cast<int>(log10(x)) + 1;
    }

    int b_digits = num_digits(b);
    int c_digits = num_digits(n / b);

    if (b_digits > c_digits) {
        cout << c_digits << '\n';
    } else {
        cout << b_digits << '\n';
    }
    return 0;
}
