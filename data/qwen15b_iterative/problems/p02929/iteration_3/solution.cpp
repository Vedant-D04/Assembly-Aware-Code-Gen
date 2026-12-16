#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    vector<int> count(2);
    for (char c : S) {
        count[c - 'W']++;
    }

    long long result = 1;
    for (int i = 0; i < N; ++i) {
        if (count[0] > 0 && count[1] > 0) {
            result = (result * 2) % MOD;
            count[0]--;
            count[1]--;
        } else if (count[0] == 0) {
            result = (result * 2) % MOD;
            count[1]--;
        } else {
            result = (result * 2) % MOD;
            count[0]--;
        }
    }

    cout << result << endl;
    return 0;
}
