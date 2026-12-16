#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Function to convert a number from base N to decimal
long long baseNToDecimal(const string& num, int base) {
    long long result = 0;
    for (char c : num) {
        if (isdigit(c)) {
            result = result * base + (c - '0');
        } else {
            result = result * base + (toupper(c) - 'A' + 10);
        }
    }
    return result;
}

// Function to count the number of trailing zeros in M! in base N
int countTrailingZeros(int base, long long M) {
    int count = 0;
    for (int i = base; M / i > 0; i *= base) {
        count += M / i;
    }
    return count;
}

int main() {
    int N;
    string M;
    while (cin >> N >> M) {
        if (N == 0 && M == "0") {
            break;
        }
        long long decimalM = baseNToDecimal(M, N);
        cout << countTrailingZeros(N, decimalM) << endl;
    }
    return 0;
}
