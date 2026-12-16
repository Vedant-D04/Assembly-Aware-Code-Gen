#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    int Q;
    cin >> Q;

    vector<int> ops(Q);
    for (int i = 0; i < Q; ++i) {
        cin >> ops[i];
    }

    // Count occurrences of each number in the operations
    vector<int> count(M + 1, 0);
    for (int a : ops) {
        count[a]++;
    }

    // Check if any number appears more than N times
    bool possible = true;
    for (int c : count) {
        if (c > N) {
            possible = false;
            break;
        }
    }

    cout << (possible ? "Yes" : "No") << '\n';

    return 0;
}
