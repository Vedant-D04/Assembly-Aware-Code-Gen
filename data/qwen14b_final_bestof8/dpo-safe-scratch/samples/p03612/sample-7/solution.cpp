#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);

    int N;
    std::cin >> N;
    std::vector<int> p(N + 1);
    for (int i = 1; i <= N; ++i) {
        std::cin >> p[i];
    }

    std::vector<bool> visited(N + 1, false);
    int operations = 0;

    for (int i = 1; i <= N; ++i) {
        if (!visited[i]) {
            int cycle_length = 0;
            int j = i;
            while (!visited[j]) {
                visited[j] = true;
                j = p[j];
                ++cycle_length;
            }
            if (cycle_length > 1) {
                operations += (cycle_length - 1);
            }
        }
    }

    std::cout << operations << "\n";

    return 0;
}
