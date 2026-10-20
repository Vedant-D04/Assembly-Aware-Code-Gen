#include <iostream>
#include <vector>

int main() {
    int N, M;
    std::cin >> N >> M;

    // Initialize a vector to keep track of the number of roads connected to each city
    std::vector<int> roadCount(N + 1, 0);

    // Read the roads and update the road count for each city
    for (int i = 0; i < M; ++i) {
        int a, b;
        std::cin >> a >> b;
        roadCount[a]++;
        roadCount[b]++;
    }

    // Print the number of roads connected to each city
    for (int i = 1; i <= N; ++i) {
        std::cout << roadCount[i] << std::endl;
    }

    return 0;
}
