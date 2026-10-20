#include <iostream>
#include <vector>

int main() {
    int N, C;
    std::cin >> N >> C;
    
    std::vector<int> cakes(C);
    for (int i = 0; i < C; ++i) {
        std::cin >> cakes[i];
    }
    
    int total_cakes = 0;
    for (int i = 0; i < C; ++i) {
        total_cakes += cakes[i];
    }
    
    int remainder = total_cakes % N;
    std::cout << remainder << std::endl;
    
    return 0;
}
