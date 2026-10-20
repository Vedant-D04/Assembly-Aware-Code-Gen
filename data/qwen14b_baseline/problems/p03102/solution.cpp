#include <iostream>
#include <vector>

int main() {
    int N, M, C;
    std::cin >> N >> M >> C;
    
    std::vector<int> B(M);
    for (int i = 0; i < M; ++i) {
        std::cin >> B[i];
    }
    
    int count = 0;
    for (int i = 0; i < N; ++i) {
        std::vector<int> A(M);
        for (int j = 0; j < M; ++j) {
            std::cin >> A[j];
        }
        
        int sum = 0;
        for (int j = 0; j < M; ++j) {
            sum += A[j] * B[j];
        }
        sum += C;
        
        if (sum > 0) {
            ++count;
        }
    }
    
    std::cout << count << std::endl;
    return 0;
}
