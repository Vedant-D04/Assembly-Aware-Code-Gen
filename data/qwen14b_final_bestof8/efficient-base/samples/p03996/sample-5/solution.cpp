#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    int Q;
    cin >> Q;

    vector<int> freq(M + 1, 0);
    for (int i = 0; i < Q; ++i) {
        int a;
        cin >> a;
        ++freq[a];
    }

    bool possible = true;
    for (int i = 1; i <= M && possible; ++i) {
        if (freq[i] % N != 0) {
            possible = false;
        }
    }

    cout << (possible ? "Yes\n" : "No\n");
    return 0;
}
