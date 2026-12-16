#include <iostream>
using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;

    // If exchanging biscuits for yen and back doesn't increase biscuits, just hit the pocket K times
    if (B <= A) {
        cout << 1 + K << endl;
        return 0;
    }

    // Calculate the maximum number of biscuits
    long long max_biscuits = 1;
    long long x = 0;
    while (x <= K) {
        long long y = K - x;
        long long biscuits = 1 + (K - x - y) + x * (B / A);
        if (biscuits > max_biscuits) {
            max_biscuits = biscuits;
        }
        x++;
    }

    cout << max_biscuits << endl;
    return 0;
}
