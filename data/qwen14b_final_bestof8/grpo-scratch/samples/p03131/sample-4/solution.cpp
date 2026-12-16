#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;

    long long max_biscuits = 0;

    // Try all possible ways to exchange yen for biscuits
    for (long long i = 0; i <= K; ++i) {
        long long biscuits_from_hit = K - i;
        long long biscuits_from_exchange = i * B;
        long long total_biscuits = biscuits_from_hit + biscuits_from_exchange;

        // Check if we can afford to exchange biscuits for yen
        if (biscuits_from_hit >= A) {
            long long exchanges = biscuits_from_hit / A;
            long long remaining_biscuits = biscuits_from_hit % A;
            total_biscuits = remaining_biscuits + exchanges * B;
        }

        max_biscuits = max(max_biscuits, total_biscuits);
    }

    cout << max_biscuits << endl;
    return 0;
}
