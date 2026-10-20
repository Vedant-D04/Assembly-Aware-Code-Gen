#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> A(N);
    
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }
    
    int swap_count = 0;
    
    for (int i = 0; i < N - 1; ++i) {
        int mini = i;
        for (int j = i + 1; j < N; ++j) {
            if (A[j] < A[mini]) {
                mini = j;
            }
        }
        if (mini != i) {
            std::swap(A[i], A[mini]);
            ++swap_count;
        }
    }
    
    for (int i = 0; i < N; ++i) {
        std::cout << A[i];
        if (i < N - 1) {
            std::cout << " ";
        }
    }
    std::cout << std::endl;
    
    std::cout << swap_count << std::endl;
    
    return 0;
}
