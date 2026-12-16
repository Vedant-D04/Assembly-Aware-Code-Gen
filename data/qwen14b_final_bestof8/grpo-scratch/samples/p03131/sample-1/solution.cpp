#include <iostream>
#include <algorithm>

int main() {
    long long K, A, B;
    std::cin >> K >> A >> B;

    long long biscuits = 1; // Initial biscuit
    long long yen = 0; // Initial yen

    // If B <= A, it's better to just hit the pocket
    if (B <= A) {
        biscuits += K;
        std::cout << biscuits << std::endl;
        return 0;
    }

    // Use exchanges to maximize biscuits
    while (K > 0) {
        if (biscuits >= A) {
            // Exchange biscuits for yen
            yen += biscuits / A;
            biscuits %= A;
        }
        if (yen > 0 && K > 1) {
            // Exchange yen for biscuits
            biscuits += yen * B;
            yen = 0;
            K -= 1; // One operation used for exchange
        }
        if (K > 0) {
            // Hit the pocket
            biscuits += 1;
            K -= 1; // One operation used for hitting the pocket
        }
    }

    std::cout << biscuits << std::endl;
    return 0;
}
