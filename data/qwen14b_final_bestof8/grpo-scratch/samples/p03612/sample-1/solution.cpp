#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> p(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> p[i];
        p[i]--; // Convert to 0-based index
    }

    int operations = 0;
    std::vector<bool> visited(N, false);

    for (int i = 0; i < N; ++i) {
        if (!visited[i] && p[i] != i) {
            int cycle_size = 0;
            int j = i;
            while (!visited[j]) {
                visited[j] = true;
                j = p[j];
                ++cycle_size;
            }
            if (cycle_size > 1) {
                operations += (cycle_size - 1);
            }
        }
    }

    std::cout << operations << std::endl;
    return 0;
}
