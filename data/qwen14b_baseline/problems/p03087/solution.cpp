#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int N, Q;
    cin >> N >> Q;
    string S;
    cin >> S;

    // Precompute the number of "AC" substrings ending at each position
    vector<int> ac_count(N + 1, 0);
    for (int i = 1; i < N; ++i) {
        if (S[i - 1] == 'A' && S[i] == 'C') {
            ac_count[i + 1] = ac_count[i] + 1;
        } else {
            ac_count[i + 1] = ac_count[i];
        }
    }

    // Process each query
    for (int q = 0; q < Q; ++q) {
        int l, r;
        cin >> l >> r;
        cout << ac_count[r] - ac_count[l - 1] << endl;
    }

    return 0;
}
