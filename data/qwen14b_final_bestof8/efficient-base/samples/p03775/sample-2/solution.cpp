#include <iostream>
#include <cmath>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    cin >> N;

    if (N < 10) {
        cout << 1 << '\n';
        return 0;
    }

    int min_digits = 10;
    for (long long i = 1; i <= sqrt(N); ++i) {
        if (N % i == 0) {
            int digits_A = to_string(i).length();
            int digits_B = to_string(N / i).length();
            min_digits = min(min_digits, max(digits_A, digits_B));
        }
    }

    cout << min_digits << '\n';
    return 0;
}
