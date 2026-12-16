#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;

    // If B <= A, it's not beneficial to exchange biscuits for yen
    if (B <= A) {
        cout << K << endl;
        return 0;
    }

    // Calculate the maximum number of biscuits
    long long max_biscuits = 0;

    // Try different numbers of exchanges
    for (long long x = 0; x <= K / 2; ++x) {
        // x is the number of times we exchange biscuits for yen
        long long biscuits_after_x_exchanges = K - x;
        long long biscuits_after_using_yens = biscuits_after_x_exchanges + (biscuits_after_x_exchanges / A) * (B - A);
        max_biscuits = max(max_biscuits, biscuits_after_using_yens);
    }

    cout << max_biscuits << endl;
    return 0;
}
