#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long K, A, B;
    cin >> K >> A >> B;

    if (A >= B) {
        cout << K + 1 << '\n';
        return 0;
    }

    long long biscuits = 0;
    long long yen = 0;

    while (K > 0) {
        if (yen > 0 && biscuits + A <= K) {
            biscuits += A * yen;
            K -= A * yen;
            yen = 0;
        } else {
            biscuits++;
            K--;
        }

        if (biscuits >= B) {
            yen += biscuits / B;
            biscuits %= B;
        }
    }

    cout << biscuits + yen * B << '\n';

    return 0;
}
