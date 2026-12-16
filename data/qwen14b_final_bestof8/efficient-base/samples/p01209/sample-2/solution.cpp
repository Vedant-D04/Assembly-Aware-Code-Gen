#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    string input;
    while (true) {
        getline(cin, input);
        if (input == "0 0") break;

        istringstream iss(input);
        iss >> N >> M;

        // Convert M from base N to decimal
        long long decimalM = 0;
        for (char c : M) {
            if (c >= '0' && c <= '9') {
                decimalM = decimalM * N + (c - '0');
            } else {
                decimalM = decimalM * N + (c - 'A' + 10);
            }
        }

        // Function to count trailing zeros in factorial of a number in base N
        auto countTrailingZeros = [&](long long num, int base) {
            long long count = 0;
            for (long long i = base; num / i >= 1; i *= base) {
                count += num / i;
            }
            return count;
        };

        // Output the number of trailing zeros in M! in base N
        cout << countTrailingZeros(decimalM, N) << '\n';
    }

    return 0;
}
