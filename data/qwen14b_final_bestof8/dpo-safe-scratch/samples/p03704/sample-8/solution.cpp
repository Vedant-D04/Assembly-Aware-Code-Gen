#include <iostream>
#include <string>

using namespace std;

// Function to reverse the digits of a number
long long reverseNumber(long long num) {
    long long reversed = 0;
    while (num > 0) {
        reversed = reversed * 10 + num % 10;
        num /= 10;
    }
    return reversed;
}

int main() {
    long long D;
    cin >> D;

    long long count = 0;

    // We start from 1 and go up to a reasonable limit
    // Since D can be as large as 10^9, we need to consider numbers that are not too large
    for (long long N = 1; N <= 1e18; ++N) {
        long long revN = reverseNumber(N);
        if (revN == N + D) {
            ++count;
        }
        // If revN becomes less than N + D, we can stop the loop
        if (revN < N + D) {
            break;
        }
    }

    cout << count << endl;
    return 0;
}
