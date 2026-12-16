#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, X;
    std::cin >> N >> X;
    
    std::vector<int> m(N);
    for(int i = 0; i < N; ++i){
        std::cin >> m[i];
    }
    
    // Sort the requirements in descending order
    std::sort(m.begin(), m.end(), std::greater<int>());
    
    int sum = 0;
    for(int i = 0; i < N; ++i){
        sum += m[i];
    }
    
    if(sum > X){
        std::cout << 0;
        return 0;
    }
    
    int remaining = X - sum;
    int maxDoughnuts = N;
    
    // Try to add more doughnuts of the least demanding type
    for(int i = N - 1; i >= 0; --i){
        int additional = remaining / m[i];
        maxDoughnuts += additional;
        remaining -= additional * m[i];
    }
    
    std::cout << maxDoughnuts;
    return 0;
}
