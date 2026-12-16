#include <iostream>
#include <algorithm>

int main() {
    long long K, A, B;
    std::cin >> K >> A >> B;

    long long biscuits = 0;
    long long yen = 0;

    for (long long i = 0; i < K; ++i) {
        if (biscuits >= A && B > A + 1) {
            // Exchange biscuits for yen
            biscuits -= A;
            ++yen;
        } else {
            // Hit the pocket
            ++biscuits;
        }
    }

    // After performing all operations, exchange all yen for biscuits
    biscuits += yen * B;

    std::cout << biscuits << std::endl;

    return 0;
}
