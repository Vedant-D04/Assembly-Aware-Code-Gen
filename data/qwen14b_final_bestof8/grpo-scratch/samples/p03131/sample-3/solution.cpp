#include <iostream>
#include <algorithm>

int main() {
    long long K, A, B;
    std::cin >> K >> A >> B;

    // Initial number of biscuits and yen
    long long biscuits = 1;
    long long yen = 0;

    // If A < B, use the exchange strategy
    if (A < B) {
        // Use hits to get enough biscuits to exchange
        long long hits = std::min(K, A - 1);
        biscuits += hits;
        K -= hits;

        // Perform exchanges
        while (K >= 2) {
            if (biscuits >= A) {
                biscuits -= A;
                yen += 1;
                biscuits += B;
            } else {
                // If not enough biscuits to exchange, hit
                biscuits++;
                K--;
            }
        }

        // Use remaining hits
        biscuits += K;
    } else {
        // If A >= B, just hit
        biscuits += K;
    }

    std::cout << biscuits << std::endl;
    return 0;
}
