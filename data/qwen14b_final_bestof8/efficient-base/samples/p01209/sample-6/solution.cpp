#include <iostream>
#include <string>
#include <cmath>

using namespace std;

// Function to convert a number from base N to decimal
long long to_decimal(const string& str, int base) {
    long long num = 0;
    for (char ch : str) {
        if (ch >= '0' && ch <= '9') {
            num = num * base + (ch - '0');
        } else {
            num = num * base + (ch - 'A' + 10);
        }
    }
    return num;
}

// Function to calculate the number of trailing zeros in M! in base N
int trailing_zeros(int base, long long M) {
    int count = 0;
    for (int i = base; i <= M; i *= base) {
        count += M / i;
    }
    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string N_str, M_str;
    while (cin >> N_str >> M_str) {
        if (N_str == "0" && M_str == "0") break;
        int N = stoi(N_str);
        long long M = to_decimal(M_str, N);
        cout << trailing_zeros(N, M) << '\n';
    }

    return 0;
}
