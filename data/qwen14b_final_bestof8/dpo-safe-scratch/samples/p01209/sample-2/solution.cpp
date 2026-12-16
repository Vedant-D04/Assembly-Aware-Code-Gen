#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

// Function to convert a base-N string to a decimal integer
long long baseNtoDecimal(const string& str, int base) {
    long long result = 0;
    for (char ch : str) {
        int digit = (ch >= 'A') ? (ch - 'A' + 10) : (ch - '0');
        result = result * base + digit;
    }
    return result;
}

// Function to count the number of trailing zeros in M! in base N
int countTrailingZeros(int N, long long M) {
    int count = 0;
    for (long long power = N; power <= M; power *= N) {
        count += M / power;
    }
    return count;
}

int main() {
    int N;
    string M_str;
    while (cin >> N >> M_str) {
        if (N == 0 && M_str == "0") break;
        
        // Convert base-N string M to decimal integer
        long long M = baseNtoDecimal(M_str, N);
        
        // Count the number of trailing zeros in M! in base N
        int trailingZeros = countTrailingZeros(N, M);
        
        // Output the result
        cout << trailingZeros << endl;
    }
    return 0;
}
