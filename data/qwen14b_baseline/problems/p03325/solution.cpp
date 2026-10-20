#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<long long> a(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
    }

    int max_operations = 0;
    for (int i = 0; i < N; ++i) {
        int operations = 0;
        while (a[i] % 2 == 0) {
            a[i] /= 2;
            ++operations;
        }
        while (a[i] % 3 == 0) {
            a[i] /= 3;
            ++operations;
        }
        if (a[i] != 1) {
            operations = 0; // If we can't reduce it to 1, no operations are valid
        }
        max_operations = std::max(max_operations, operations);
    }

    std::cout << max_operations << std::endl;
    return 0;
}
