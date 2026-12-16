#include <iostream>
#include <cmath>
#include <cstdint>

using namespace std;

int main() {
    long long n;
    cin >> n;

    long long a = static_cast<long long>(sqrt(n));
    long long b = a;
    long long c = n / a;

    // Function to count digits
    auto count_digits = [](long long x) -> int {
        int digits = 0;
        do {
            x /= 10;
            ++digits;
        } while (x > 0);
        return digits;
    };

    // Check if b is a factor of n
    if (n % b == 0) {
        c = n / b;
    } else {
        // If not, decrement b and check again
        --b;
        while (n % b != 0 && b > 0) {
            --b;
        }
        if (b == 0) {
            b = 1;
            c = n;
        } else {
            c = n / b;
        }
    }

    int b_digits = count_digits(b);
    int c_digits = count_digits(c);

    cout << max(b_digits, c_digits) << '\n';

    return 0;
}
