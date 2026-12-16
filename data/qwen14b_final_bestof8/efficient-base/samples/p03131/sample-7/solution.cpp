#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;

    // Fast I/O settings
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long biscuits = 0;
    long long yen = 0;

    while (K > 0) {
        if (yen == 0 && biscuits < A) {
            // Hit the pocket
            biscuits++;
            K--;
        } else if (yen > 0 && biscuits >= A) {
            // Exchange yen for biscuits
            long long exchange_biscuits = min(B * yen, K);
            biscuits += exchange_biscuits / B;
            yen -= exchange_biscuits / B;
            K -= exchange_biscuits / B;
        } else if (biscuits >= A) {
            // Exchange biscuits for yen
            long long exchange_yen = min(biscuits / A, K);
            biscuits -= exchange_yen * A;
            yen += exchange_yen;
            K -= exchange_yen;
        } else {
            // Hit the pocket
            biscuits++;
            K--;
        }
    }

    cout << biscuits << '\n';
    return 0;
}
