#include <functional>
#include <iostream>
#include <vector>
#include <unordered_set>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::vector<int> parent(N + 1);
    for (int i = 1; i <= N; ++i) {
        parent[i] = i;
    }

    std::function<int(int)> find = [&](int u) -> int {
        if (parent[u] == u) return u;
        return parent[u] = find(parent[u]);
    };

    auto unite = [&](int u, int v) {
        u = find(u);
        v = find(v);
        if (u != v) {
            parent[v] = u;
        }
    };

    for (int i = 0; i < M; ++i) {
        int x, y;
        std::cin >> x >> y;
        unite(x, y);
    }

    std::unordered_set<int> unique_boxes;
    for (int i = 1; i <= N; ++i) {
        unique_boxes.insert(find(i));
    }

    std::cout << unique_boxes.size() << std::endl;

    return 0;
}
