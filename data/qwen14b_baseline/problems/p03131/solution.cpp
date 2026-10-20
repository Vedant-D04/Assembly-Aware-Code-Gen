#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;

    // If exchanging biscuits for yen and then back to biscuits is not beneficial,
    // then the best strategy is just to hit the pocket K times.
    if (B <= A + 1) {
        cout << K + 1 << endl;
        return 0;
    }

    // Otherwise, we can use the exchange operations to maximize the number of biscuits.
    // First, we hit the pocket K times to get K biscuits.
    long long biscuits = K;
    long long yen = 0;

    // We exchange biscuits for yen as long as it's beneficial.
    while (biscuits >= A) {
        yen += biscuits / A;
        biscuits %= A;
    }

    // Then, we exchange yen back to biscuits.
    biscuits += yen * B;

    cout << biscuits << endl;
    return 0;
}
