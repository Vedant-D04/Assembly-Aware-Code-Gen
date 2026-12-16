#include <cstdio>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    scanf("%d %d", &n, &m);

    std::vector<int> sequence(n);
    for (int i = 0; i < n; ++i) {
        sequence[i] = i + 1;
    }

    std::vector<int> pos(n + 1, -1);
    for (int i = 0; i < n; ++i) {
        pos[sequence[i]] = i;
    }

    while (m--) {
        int e;
        scanf("%d", &e);

        if (pos[e] != -1) {
            int idx = pos[e];
            int value = sequence[idx];

            // Move the element to the front
            for (int j = idx; j > 0; --j) {
                sequence[j] = sequence[j - 1];
                pos[sequence[j]] = j;
            }
            sequence[0] = value;
            pos[value] = 0;
        }
    }

    for (int i = 0; i < n; ++i) {
        printf("%d\n", sequence[i]);
    }

    return 0;
}
