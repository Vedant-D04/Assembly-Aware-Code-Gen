#include <iostream>
using namespace std;

// Function to calculate reverse of a number
long long rev(long long n) {
    long long reversed = 0;
    while (n > 0) {
        reversed = reversed * 10 + n % 10;
        n /= 10;
    }
    return reversed;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long D;
    cin >> D;

    long long count = 0;
    // Iterate over possible values of N
    for (long long N = 1; N <= 1000000000 - D; ++N) {
        if (rev(N) == N + D) {
            ++count;
        }
    }

    cout << count << '\n';
    return 0;
}
