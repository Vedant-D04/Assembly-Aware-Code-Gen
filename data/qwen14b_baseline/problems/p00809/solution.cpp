#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

int main() {
    int n;
    while (cin >> n && n != 0) {
        int S;
        cin >> S;
        vector<int> M(2 * n);
        for (int i = 0; i < 2 * n; ++i) {
            cin >> M[i];
        }

        // Calculate Grundy numbers for each player
        vector<int> grundy(2 * n);
        for (int i = 0; i < 2 * n; ++i) {
            grundy[i] = (M[i] + 1) % 2;
        }

        // Calculate the Nim-sum of the Grundy numbers of your team
        int nim_sum = 0;
        for (int i = 0; i < n; ++i) {
            nim_sum ^= grundy[2 * i];
        }

        // If the Nim-sum is non-zero, your team has a winning strategy
        if (nim_sum != 0) {
            cout << 1 << endl;
        } else {
            cout << 0 << endl;
        }
    }
    return 0;
}
