#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;

    std::vector<int> pos(n + 1);
    std::vector<int> seq(n);

    for (int i = 1; i <= n; ++i) {
        pos[i] = i - 1;
        seq[i - 1] = i;
    }

    while (m--) {
        int e;
        std::cin >> e;
        if (pos[e] != 0) {
            int p = pos[e];
            pos[e] = 0;
            seq.erase(seq.begin() + p);
            seq.insert(seq.begin(), e);
            for (int i = 1; i <= n; ++i) {
                if (seq[pos[i]] > e) {
                    --pos[i];
                }
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        std::cout << seq[i] << "\n";
    }

    return 0;
}
