#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

#define rep(i, n) for (int i = 0; i < n; ++i)

const int INF = 1e9 + 7;

int main() {
    int R, C, N;
    scanf("%d %d %d", &R, &C, &N);

    vector<pair<int, int>> positions(N);
    vector<int> values(N);
    for (int i = 0; i < N; ++i) {
        int r, c;
        long long a;
        scanf("%d %d %lld", &r, &c, &a);
        positions[i] = {r - 1, c - 1};
        values[i] = a;
    }

    vector<int> rows(R, INF);
    vector<int> cols(C, INF);

    for (int i = 0; i < N; ++i) {
        int r = positions[i].first;
        int c = positions[i].second;
        int val = values[i];

        if (rows[r] == INF && cols[c] == INF) {
            rows[r] = val;
            cols[c] = val;
        } else if (rows[r] == INF) {
            rows[r] = val - cols[c];
        } else if (cols[c] == INF) {
            cols[c] = val - rows[r];
        } else if (rows[r] + cols[c] != val) {
            printf("No\n");
            return 0;
        }
    }

    for (int i = 0; i < N; ++i) {
        int r = positions[i].first;
        int c = positions[i].second;
        int val = values[i];
        if (rows[r] + cols[c] != val) {
            printf("No\n");
            return 0;
        }
    }

    printf("Yes\n");
    return 0;
}
