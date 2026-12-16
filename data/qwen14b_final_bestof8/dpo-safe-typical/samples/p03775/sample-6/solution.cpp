#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long n;
    cin >> n;

    long long a = 1;
    long long b = n;
    long long min_digits = 10; // Maximum possible digits for N <= 10^10

    for (long long i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            a = i;
            b = n / i;
            long long digits_a = 1, digits_b = 1;
            long long temp = a;
            while (temp >= 10) {
                temp /= 10;
                digits_a++;
            }
            temp = b;
            while (temp >= 10) {
                temp /= 10;
                digits_b++;
            }
            min_digits = min(min_digits, max(digits_a, digits_b));
        }
    }

    cout << min_digits << '\n';
    return 0;
}
