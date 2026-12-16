#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long n;
    cin >> n;

    long b = static_cast<long>(sqrt(n));
    long c = 0;
    for (int i = b; i >= 1; --i) {
        if (n % i == 0) {
            b = i;
            c = n / b;
            break;
        }
    }

    // Function to count digits using integer logarithm
    auto countDigits = [](long num) -> int {
        return num == 0 ? 1 : static_cast<int>(log10(num)) + 1;
    };

    int b_digits = countDigits(b);
    int c_digits = countDigits(c);

    if (b_digits > c_digits) {
        cout << c_digits << '\n';
    } else {
        cout << b_digits << '\n';
    }

    return 0;
}
