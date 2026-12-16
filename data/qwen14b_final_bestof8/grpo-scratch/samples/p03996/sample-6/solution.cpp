#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    int N, M;
    std::cin >> N >> M;
    int Q;
    std::cin >> Q;

    std::vector<int> operations(Q);
    for (int i = 0; i < Q; ++i) {
        std::cin >> operations[i];
    }

    // Check if all operations are the same
    bool all_same = true;
    for (int i = 1; i < Q; ++i) {
        if (operations[i] != operations[0]) {
            all_same = false;
            break;
        }
    }

    // If all operations are the same, it's always possible
    if (all_same) {
        std::cout << "Yes" << std::endl;
        return 0;
    }

    // Count occurrences of each operation
    std::unordered_map<int, int> count;
    for (int op : operations) {
        count[op]++;
    }

    // Check if we can achieve the same state for all arrays
    bool possible = true;
    for (int i = 1; i <= M; ++i) {
        if (count[i] % N != 0) {
            possible = false;
            break;
        }
    }

    if (possible) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}
