#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;

    // Iterate over possible values of X
    for (int X = 1; X <= N; ++X) {
        int taxed_price = static_cast<int>(X * 1.08);
        if (taxed_price == N) {
            cout << X << endl;
            return 0;
        }
    }

    // If no valid X is found
    cout << ":" << endl;
    return 0;
}
