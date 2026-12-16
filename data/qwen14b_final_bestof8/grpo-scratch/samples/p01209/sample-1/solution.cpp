#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

// Function to convert a number from base N to decimal
long long toDecimal(const string& num, int base) {
    long long result = 0;
    unordered_map<char, int> digitMap;
    for (int i = 0; i < 10; ++i) {
        digitMap['0' + i] = i;
    }
    for (int i = 0; i < 26; ++i) {
        digitMap['A' + i] = 10 + i;
    }

    for (char c : num) {
        result = result * base + digitMap[c];
    }
    return result;
}

// Function to count the number of trailing zeros in factorial of num in base N
int countTrailingZeros(int base, long long num) {
    int count = 0;
    for (int i = base; i <= num; i *= base) {
        count += num / i;
    }
    return count;
}

int main() {
    int N;
    string M;
    while (cin >> N >> M) {
        if (N == 0 && M == "0") break;
        
        // Convert M from base N to decimal
        long long decimalM = toDecimal(M, N);
        
        // Count the number of trailing zeros in decimalM! in base N
        int trailingZeros = countTrailingZeros(N, decimalM);
        
        // Output the result
        cout << trailingZeros << endl;
    }
    return 0;
}
