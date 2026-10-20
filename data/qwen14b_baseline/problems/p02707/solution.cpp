#include <iostream>
#include <vector>

int main() {
    int N;
    std::cin >> N;
    
    std::vector<int> subordinates(N + 1, 0);
    
    for (int i = 2; i <= N; ++i) {
        int boss;
        std::cin >> boss;
        subordinates[boss]++;
    }
    
    for (int i = 1; i <= N; ++i) {
        std::cout << subordinates[i] << "\n";
    }
    
    return 0;
}
