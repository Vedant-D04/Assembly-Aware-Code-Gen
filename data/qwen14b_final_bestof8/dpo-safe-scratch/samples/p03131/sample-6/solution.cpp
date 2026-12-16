#include <bits/stdc++.h>
using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;

    // Initial biscuits after hitting the pocket K times
    long long biscuits = K;

    // Number of exchanges we can make
    long long exchanges = K / A;

    // Biscuits gained from each exchange
    biscuits += exchanges * (B - A);

    // Remaining biscuits after exchanges
    biscuits += K % A;

    cout << biscuits << endl;
    return 0;
}
