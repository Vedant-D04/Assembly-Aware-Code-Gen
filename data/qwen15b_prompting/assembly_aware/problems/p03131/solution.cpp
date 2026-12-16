#include <iostream>
#include <limits>

using namespace std;

int main() {
    int K, A, B;
    cin >> K >> A >> B;

    // Calculate the maximum number of biscuits using the formula
    long long max_biscuits = K * A + (K / B);

    cout << max_biscuits << endl;

    return 0;
}
