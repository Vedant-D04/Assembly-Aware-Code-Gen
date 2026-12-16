#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N;
        string M;
        cin >> N >> M;
        if (N == 0 && M == "0") break;

        // Convert M from base N to decimal
        long long decimalM = 0;
        for (char c : M) {
            if (c >= '0' && c <= '9') {
                decimalM = decimalM * N + (c - '0');
            } else {
                decimalM = decimalM * N + (c - 'A' + 10);
            }
        }

        // Count the number of trailing zeros in M! in base N
        int trailingZeros = 0;
        for (int i = N; decimalM / i > 0; i *= N) {
            trailingZeros += decimalM / i;
        }

        cout << trailingZeros << '\n';
    }

    return 0;
}
