#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;

const int INF = 1e9 + 7;

int main() {
    int R, C, N;
    scanf("%d%d%d", &R, &C, &N);

    vector<pair<int, int>> coords(N);
    vector<long long> values(N);

    for (int i = 0; i < N; ++i) {
        int r, c;
        long long a;
        scanf("%d%d%lld", &r, &c, &a);
        coords[i] = {r - 1, c - 1};
        values[i] = a;
    }

    vector<long long> rows(R, INF);
    vector<long long> cols(C, INF);

    for (int i = 0; i < N; ++i) {
        int r = coords[i].first;
        int c = coords[i].second;
        long long val = values[i];

        if (rows[r] == INF) {
            rows[r] = val - cols[c];
        } else if (cols[c] == INF) {
            cols[c] = val - rows[r];
        } else if (val != rows[r] + cols[c]) {
            printf("No\n");
            return 0;
        }
    }

    for (int i = 0; i < N; ++i) {
        int r = coords[i].first;
        int c = coords[i].second;
        long long val = values[i];

        if (val != rows[r] + cols[c]) {
            printf("No\n");
            return 0;
        }
    }

    printf("Yes\n");
    return 0;
}
