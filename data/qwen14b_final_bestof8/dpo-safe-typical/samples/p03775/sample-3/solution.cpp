#include <iostream>
#include <cmath>
#include <climits>

using namespace std;

int main() {
    long n;
    cin >> n;

    long long a = static_cast<long long>(sqrt(n));
    long long b = 0;
    for (long long i = a; i >= 1; --i) {
        if (n % i == 0) {
            b = n / i;
            break;
        }
    }

    int b_digits = (int)log10(b) + 1;
    int a_digits = (int)log10(a) + 1;

    cout << max(b_digits, a_digits) << '\n';
    return 0;
}
