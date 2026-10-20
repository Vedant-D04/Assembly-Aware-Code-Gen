#include <iostream>
using namespace std;

int main() {
    int N, K, X, Y;
    cin >> N >> K >> X >> Y;

    int totalFee = 0;
    if (N <= K) {
        totalFee = N * X;
    } else {
        totalFee = K * X + (N - K) * Y;
    }

    cout << totalFee << endl;
    return 0;
}
