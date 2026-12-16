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

    // Count occurrences of each operation
    vector<int> count(M + 1, 0);
    for (int op : ops) {
        count[op]++;
    }

    // Check if all counts are divisible by N
    bool possible = true;
    for (int c : count) {
        if (c % N != 0) {
            possible = false;
            break;
        }
    }

    cout << (possible ? "Yes" : "No") << "\n";

    return 0;
}
