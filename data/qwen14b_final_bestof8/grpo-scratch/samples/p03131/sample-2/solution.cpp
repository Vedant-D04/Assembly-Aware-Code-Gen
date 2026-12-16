#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;

    // If exchanging biscuits for yen and then back to biscuits is not beneficial,
    // then the best strategy is just to hit the pocket K times.
    if (B <= A + 1) {
        cout << K << endl;
        return 0;
    }

    // Calculate the maximum number of biscuits we can get
    // by exchanging biscuits for yen at most once.
    long long max_biscuits = K; // Only hitting the pocket
    long long exchange_count = min(K / A, K / (A + 1));
    for (long long i = 0; i <= exchange_count; ++i) {
        long long biscuits_after_exchanging = K - i * A;
        long long biscuits_after_getting_yen = biscuits_after_exchanging;
        long long yen = i;
        if (yen > 0) {
            biscuits_after_getting_yen = biscuits_after_exchanging + yen * B;
        }
        max_biscuits = max(max_biscuits, biscuits_after_getting_yen);
    }

    cout << max_biscuits << endl;
    return 0;
}
