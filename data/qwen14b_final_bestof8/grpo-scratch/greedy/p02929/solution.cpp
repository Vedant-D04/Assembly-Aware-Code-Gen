#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    // Count the number of black and white squares
    int black_count = 0;
    for (char c : S) {
        if (c == 'B') {
            black_count++;
        }
    }

    // If the number of black squares is not even, it's impossible to make all squares white
    if (black_count % 2 != 0) {
        cout << 0 << endl;
        return 0;
    }

    // Calculate the number of ways to pair up the black squares
    long long result = 1;
    int current_black = 0;
    for (int i = 0; i < 2 * N; ++i) {
        if (S[i] == 'B') {
            current_black++;
            if (current_black % 2 == 0) {
                result = (result * (current_black / 2)) % MOD;
            }
        }
    }

    cout << result << endl;
    return 0;
}
