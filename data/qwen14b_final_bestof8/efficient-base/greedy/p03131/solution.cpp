#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long K, A, B;
    cin >> K >> A >> B;

    if (A >= B) {
        // If exchanging biscuits for yen is not beneficial, just hit the pocket K times
        cout << K << '\n';
        return 0;
    }

    // Calculate the maximum number of biscuits
    long long max_biscuits = 0;
    long long biscuits = 0;
    long long yen = 0;

    // Try to exchange biscuits for yen as much as possible
    while (biscuits >= A && K > 0) {
        yen += biscuits / A;
        biscuits %= A;
        K--;
    }

    // Hit the pocket until we run out of operations
    biscuits += K;

    // Try to exchange yen back to biscuits
    biscuits += yen * B;

    cout << biscuits << '\n';

    return 0;
}
