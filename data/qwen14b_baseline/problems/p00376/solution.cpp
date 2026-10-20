#include <iostream>
#include <cmath>

int main() {
    int x1, x2;
    std::cin >> x1 >> x2;
    
    int distance = std::abs(x1 - x2);
    std::cout << distance << std::endl;
    
    return 0;
}
