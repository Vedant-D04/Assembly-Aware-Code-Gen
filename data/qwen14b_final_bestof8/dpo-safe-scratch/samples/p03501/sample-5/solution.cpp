#include <iostream>
#include <algorithm>

int main() {
    int N, A, B;
    std::cin >> N >> A >> B;
    
    int plan1 = A * N;
    int plan2 = B;
    
    std::cout << std::min(plan1, plan2) << std::endl;
    
    return 0;
}
