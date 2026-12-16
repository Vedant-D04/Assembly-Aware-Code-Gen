#include <iostream>
#include <string>
#include <vector>
#include <cmath>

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

        // Function to calculate the number of trailing zeros in base N
        auto trailingZerosBaseN = [](long long num, int base) -> int {
            int count = 0;
            for (int p = base; num / p > 0; p *= base) {
                count += num / p;
            }
            return count;
        };

        cout << trailingZerosBaseN(decimalM, N) << "\n";
    }

    return 0;
}
