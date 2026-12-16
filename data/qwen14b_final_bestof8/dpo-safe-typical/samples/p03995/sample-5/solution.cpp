#include <cstdio>
#include <vector>

int main() {
    int R, C, N;
    scanf("%d %d %d", &R, &C, &N);

    std::vector<int> x(N), y(N);
    std::vector<long long> a(N);
    for (int i = 0; i < N; ++i) {
        scanf("%d %d %lld", &x[i], &y[i], &a[i]);
        x[i]--; y[i]--;
    }

    std::vector<long long> row(R, 0), col(C, 0);
    for (int i = 0; i < N; ++i) {
        row[x[i]] += a[i];
        col[y[i]] -= a[i];
    }

    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            long long target = row[i] - col[j];
            if (target < 0) {
                printf("No\n");
                return 0;
            }
        }
    }

    printf("Yes\n");
    return 0;
}
