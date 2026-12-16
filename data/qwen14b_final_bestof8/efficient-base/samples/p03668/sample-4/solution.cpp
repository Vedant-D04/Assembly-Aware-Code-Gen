#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;

    // Count the number of edges connected to vertex 1
    int edges_to_vertex_1 = 0;

    for (int i = 0; i < N - 1; ++i) {
        int x, y;
        std::cin >> x >> y;
        if (x == 1 || y == 1) {
            ++edges_to_vertex_1;
        }
    }

    // Determine the winner based on the parity of edges_to_vertex_1
    if (edges_to_vertex_1 % 2 == 1) {
        std::cout << "Alice\n";
    } else {
        std::cout << "Bob\n";
    }

    return 0;
}
