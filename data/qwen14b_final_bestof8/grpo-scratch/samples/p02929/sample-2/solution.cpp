#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    string S;
    cin >> N >> S;

    // Count the number of black squares
    int blackCount = 0;
    for (char c : S) {
        if (c == 'B') {
            blackCount++;
        }
    }

    // If the number of black squares is not equal to N, it's impossible to make all squares white
    if (blackCount != N) {
        cout << 0 << endl;
        return 0;
    }

    // Calculate the number of ways to pair the black squares
    long long result = 1;
    for (int i = 1; i <= N; ++i) {
        result = (result * i) % MOD;
    }

    cout << result << endl;
    return 0;
}
