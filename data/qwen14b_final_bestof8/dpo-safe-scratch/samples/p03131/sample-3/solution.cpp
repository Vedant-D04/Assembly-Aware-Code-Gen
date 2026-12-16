#include <iostream>
using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;

    if (B > A) {
        // Case 1: B > A
        // First, hit the pocket K times to get K biscuits
        // Then, exchange as many biscuits as possible for yen
        // Each exchange uses A biscuits and gives 1 yen
        // Finally, exchange all the yen back to biscuits using B biscuits per yen
        long long biscuits = K;
        long long yen = biscuits / A;
        biscuits %= A;
        biscuits += yen * B;
        cout << biscuits << endl;
    } else {
        // Case 2: B <= A
        // Simply hit the pocket K times to get K biscuits
        cout << K << endl;
    }

    return 0;
}
