#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    vector<bitset<31>> likes(N);
    for (int i = 0; i < N; ++i) {
        int K;
        cin >> K;
        likes[i].reset();
        for (int j = 0; j < K; ++j) {
            int food;
            cin >> food;
            likes[i].set(food - 1);
        }
    }
    bitset<31> common = likes[0];
    for (int i = 1; i < N; ++i) {
        common &= likes[i];
    }
    cout << common.count() << endl;
    return 0;
}
