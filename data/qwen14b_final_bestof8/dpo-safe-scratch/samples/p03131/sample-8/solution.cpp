#include <iostream>
using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;

    long long biscuits = 0;
    long long yen = 0;

    // If A > B, we want to maximize conversions
    if (A > B) {
        // First, calculate how many full cycles of A biscuits we can get
        long long full_cycles = K / (A + 1);
        long long remaining_operations = K % (A + 1);

        // Each full cycle gives us B biscuits more than A
        biscuits += full_cycles * B;

        // Remaining operations: either hit or exchange
        if (remaining_operations > 0) {
            // If we have enough for one exchange, do it
            if (biscuits >= A) {
                biscuits -= A;
                biscuits += B;
                remaining_operations--;
            }
            // Hit the rest
            biscuits += remaining_operations;
        }
    } else {
        // If A <= B, just hit until we can exchange
        biscuits = K;
    }

    cout << biscuits << endl;
    return 0;
}
