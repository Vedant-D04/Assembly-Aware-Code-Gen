#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long n;
    cin >> n;

    long a = static_cast<long>(pow(n, 0.5));
    long b = n / a;
    if (a * b != n) {
        a--;
        b = n / a;
    }

    int b_digits = static_cast<int>(log10(b)) + 1;
    int c_digits = static_cast<int>(log10(a)) + 1;

    if (b_digits > c_digits) cout << b_digits << '\n';
    else cout << c_digits << '\n';

    return 0;
}
