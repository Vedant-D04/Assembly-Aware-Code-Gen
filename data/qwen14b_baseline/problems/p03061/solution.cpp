#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Calculate the GCD of all elements
    int gcd_all = A[0];
    for (int i = 1; i < N; ++i) {
        gcd_all = gcd(gcd_all, A[i]);
    }

    // If the GCD of all elements is already the maximum possible, return it
    if (gcd_all == 1) {
        cout << 1000000000 << endl;
        return 0;
    }

    // Check if we can increase the GCD by replacing any element
    for (int i = 0; i < N; ++i) {
        int new_gcd = gcd(gcd_all, 1000000000 / gcd_all * A[i] + 1000000000 % gcd_all);
        if (new_gcd > gcd_all) {
            cout << new_gcd << endl;
            return 0;
        }
    }

    // If no replacement increases the GCD, return the current GCD
    cout << gcd_all << endl;
    return 0;
}
