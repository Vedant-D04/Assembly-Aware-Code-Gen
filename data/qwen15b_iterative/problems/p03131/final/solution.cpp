#include <iostream>
#include <limits>

using namespace std;

int main() {
    int K, A, B;
    cin >> K >> A >> B;

    // Initialize the maximum number of biscuits
    long long max_biscuits = 0;

    // Iterate through each operation
    for (int i = 0; i < K; ++i) {
        if (i % 2 == 0) {
            // Hit the pocket
            max_biscuits += 1;
        } else {
            // Exchange A biscuits to 1 yen
            max_biscuits += A;
        }
    }

    // If there is any remaining yen, exchange it to B biscuits
    if (max_biscuits % B != 0) {
        max_biscuits += B - (max_biscuits % B);
    }

    cout << max_biscuits << endl;

    return 0;
}
