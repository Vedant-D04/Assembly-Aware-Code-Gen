#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int R, C, N;
    scanf("%d %d %d", &R, &C, &N);

    vector<int> x(N), y(N);
    vector<long long> a(N);

    for (int i = 0; i < N; ++i) {
        scanf("%d %d %lld", &x[i], &y[i], &a[i]);
        --x[i]; --y[i];
    }

    vector<long long> row(R, 0);
    vector<long long> col(C, 0);
    vector<bool> has_value(R * C, false);

    for (int i = 0; i < N; ++i) {
        int idx = x[i] * C + y[i];
        if (has_value[idx]) {
            printf("No\n");
            return 0;
        }
        has_value[idx] = true;
        row[x[i]] += a[i];
        col[y[i]] += a[i];
    }

    for (int i = 0; i < R; ++i) {
        if (row[i] % 2 != 0) {
            printf("No\n");
            return 0;
        }
    }

    for (int j = 0; j < C; ++j) {
        if (col[j] % 2 != 0) {
            printf("No\n");
            return 0;
        }
    }

    printf("Yes\n");
    return 0;
}
