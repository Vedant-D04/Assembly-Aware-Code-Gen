#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    long long Q;
    cin >> N >> M >> Q;

    vector<int> freq(M + 1, 0);
    for (long long i = 0; i < Q; ++i) {
        int a;
        cin >> a;
        ++freq[a];
    }

    for (int i = 1; i <= M; ++i) {
        if (freq[i] % N != 0) {
            cout << "No\n";
            return 0;
        }
    }

    cout << "Yes\n";
    return 0;
}
