#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, X;
    std::cin >> N >> X;
    
    std::vector<int> m(N);
    int sum = 0;
    for (int i = 0; i < N; ++i) {
        std::cin >> m[i];
        sum += m[i];
    }
    
    // Each kind must have at least one doughnut
    X -= sum;
    
    // Sort in descending order to maximize the number of additional doughnuts
    std::sort(m.begin(), m.end(), std::greater<int>());
    
    int max_doughnuts = N; // Initial doughnuts for each kind
    for (int i = 0; i < N && X >= m[i]; ++i) {
        max_doughnuts += X / m[i];
        X %= m[i];
    }
    
    std::cout << max_doughnuts << std::endl;
    return 0;
}
