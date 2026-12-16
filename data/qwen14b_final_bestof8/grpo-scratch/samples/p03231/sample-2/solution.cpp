#include <iostream>
#include <string>
#include <vector>
#include <numeric>

using namespace std;

// Function to compute the greatest common divisor (GCD)
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int main() {
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    // Compute the least common multiple (LCM) of N and M
    int lcm = (N * M) / gcd(N, M);

    // Check if we can construct the good string
    bool canConstruct = true;
    for (int i = 0; i < lcm; ++i) {
        char sChar = (i % N == 0) ? S[i / N] : '\0';
        char tChar = (i % M == 0) ? T[i / M] : '\0';

        if (sChar != '\0' && tChar != '\0' && sChar != tChar) {
            canConstruct = false;
            break;
        }
    }

    if (canConstruct) {
        cout << lcm << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}
