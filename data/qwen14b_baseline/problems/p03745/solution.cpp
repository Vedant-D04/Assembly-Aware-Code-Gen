#include <iostream>
#include <vector>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    int count = 1;
    bool increasing = true;
    bool decreasing = true;

    for (int i = 1; i < N; ++i) {
        if (A[i] > A[i - 1]) {
            decreasing = false;
        }
        if (A[i] < A[i - 1]) {
            increasing = false;
        }
        if (!increasing && !decreasing) {
            count++;
            increasing = true;
            decreasing = true;
        }
    }

    std::cout << count << std::endl;
    return 0;
}
