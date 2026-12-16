#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long K, A, B;
    cin >> K >> A >> B;

    long long biscuits = 0;
    long long yen = 0;

    // If exchanging biscuits for yen is not profitable, just hit the pocket K times
    if (B <= A) {
        biscuits = K;
    } else {
        // Calculate the optimal number of exchanges
        long long max_exchanges = K / (A + 1);
        long long remaining_operations = K % (A + 1);

        // Perform the optimal number of exchanges
        biscuits = max_exchanges * B;
        yen = max_exchanges;

        // Distribute the remaining operations
        if (remaining_operations > 0) {
            biscuits += min(remaining_operations, A);
        }
    }

    cout << biscuits << '\n';

    return 0;
}
