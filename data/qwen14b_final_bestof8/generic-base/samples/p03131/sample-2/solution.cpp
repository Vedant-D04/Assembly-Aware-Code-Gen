#include <iostream>
using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;
    
    // If exchanging biscuits for yen and then back to biscuits gives no benefit, just hit K times
    if (B <= A + 1) {
        cout << K;
    } else {
        // Calculate the optimal number of exchanges
        long long exchanges = (K - 1) / (A + 1);
        long long remaining_hits = K - exchanges * (A + 1);
        long long max_biscuits = exchanges * (B - A) + remaining_hits;
        cout << max_biscuits;
    }
    return 0;
}
