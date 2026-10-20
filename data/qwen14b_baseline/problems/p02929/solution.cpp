#include <iostream>
#include <vector>
#include <string>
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

    int num_black = black_positions.size();
    if (num_black % 2 != 0) {
        cout << 0 << endl;
        return 0;
    }

    long long result = 1;
    for (int i = 0; i < num_black / 2; ++i) {
        int gap = black_positions[2 * i + 1] - black_positions[2 * i];
        result = (result * gap) % MOD;
    }

    cout << result << endl;
    return 0;
}
