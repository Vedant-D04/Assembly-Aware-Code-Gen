#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long n;
    cin >> n;

    long long a = 1;
    long long b = n;
    int min_digits = 11; // Maximum possible digits for a number <= 10^10

    for (long long i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            a = i;
            b = n / i;
            int digits_a = 0, digits_b = 0;
            long long temp_a = a, temp_b = b;
            
            while (temp_a > 0) {
                digits_a++;
                temp_a /= 10;
            }
            while (temp_b > 0) {
                digits_b++;
                temp_b /= 10;
            }
            
            int digits = max(digits_a, digits_b);
            if (digits < min_digits) {
                min_digits = digits;
            }
        }
    }

    cout << min_digits << '\n';
    return 0;
}
