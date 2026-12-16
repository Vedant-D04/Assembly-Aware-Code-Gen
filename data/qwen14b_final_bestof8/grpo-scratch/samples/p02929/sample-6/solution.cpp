#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    vector<int> black_positions;
    for (int i = 0; i < 2 * N; ++i) {
        if (S[i] == 'B') {
            black_positions.push_back(i);
        }
    }

    int m = black_positions.size();
    if (m % 2 != 0) {
        cout << 0 << endl;
        return 0;
    }

    // Calculate the number of ways to pair the black squares
    long long result = 1;
    for (int i = 0; i < m / 2; ++i) {
        result = (result * (black_positions[2 * i + 1] - black_positions[2 * i])) % MOD;
    }

    cout << result << endl;
    return 0;
}
