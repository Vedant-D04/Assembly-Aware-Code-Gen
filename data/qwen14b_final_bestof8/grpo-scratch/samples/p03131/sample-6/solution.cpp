#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;

    // Calculate the maximum number of biscuits
    long long max_biscuits = K + (B - A) * (K / A);

    cout << max_biscuits << endl;

    return 0;
}
