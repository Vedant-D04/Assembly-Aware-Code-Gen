#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long long n;
    cin >> n;

    long long a = static_cast<long long>(sqrt(n));
    long long b = n / a;
    while (n % b != 0) {
        --a;
        b = n / a;
    }

    int b_digits = static_cast<int>(log10(b)) + 1;
    int c_digits = static_cast<int>(log10(a)) + 1;

    cout << min(b_digits, c_digits) << '\n';
    return 0;
}
