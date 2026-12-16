#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;

    // If exchanging biscuits for yen and then back to biscuits is not beneficial,
    // the best strategy is just to hit the pocket K times.
    if (B <= A + 1) {
        cout << K << endl;
        return 0;
    }

    // Otherwise, we should try to maximize the number of biscuits.
    // We can hit the pocket until we have enough biscuits to exchange for yen,
    // then exchange them for biscuits, and repeat.
    // The optimal strategy is to exchange as soon as we have A biscuits,
    // and then use the yen to get more biscuits.
    long long biscuits = 0;
    long long hits = min(K, A);
    biscuits += hits;
    K -= hits;

    // Now we have at least A biscuits, so we can start exchanging.
    // Each exchange gives us B - A biscuits more than hitting the pocket.
    long long exchanges = K / (A + 1);
    biscuits += exchanges * (B - A);
    K -= exchanges * (A + 1);

    // Finally, we hit the pocket the remaining number of times.
    biscuits += K;

    cout << biscuits << endl;
    return 0;
}
