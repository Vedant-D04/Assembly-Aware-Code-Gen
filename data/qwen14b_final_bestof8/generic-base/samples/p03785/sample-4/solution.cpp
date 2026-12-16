#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, C, K;
    std::cin >> N >> C >> K;
    
    std::vector<int> T(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> T[i];
    }
    
    std::sort(T.begin(), T.end());
    
    int buses = 0;
    int i = 0;
    while (i < N) {
        int last_departure = T[i] + K;
        int count = 0;
        
        while (i < N && T[i] <= last_departure) {
            ++count;
            if (count == C) {
                break;
            }
            ++i;
        }
        
        ++buses;
    }
    
    std::cout << buses << std::endl;
    return 0;
}
