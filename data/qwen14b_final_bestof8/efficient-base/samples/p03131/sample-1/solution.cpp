#include <iostream>
#include <algorithm>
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

    // Calculate the maximum number of biscuits by considering the optimal exchange strategy
    long long biscuits = 0;
    long long yen = 0;

    // First, hit the pocket until we can exchange biscuits for yen
    while (biscuits < A && K > 0) {
        biscuits++;
        K--;
    }

    // Now, exchange biscuits for yen as long as it is beneficial
    while (biscuits >= A && K > 0) {
        yen += biscuits / A;
        biscuits %= A;
        K -= biscuits / A;
        biscuits += yen * B;
        yen = 0;
    }

    // Finally, hit the pocket the remaining times
    biscuits += K;

    cout << biscuits << '\n';
    return 0;
}
