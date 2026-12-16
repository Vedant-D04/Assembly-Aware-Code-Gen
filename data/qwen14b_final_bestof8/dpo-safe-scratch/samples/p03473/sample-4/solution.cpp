#include <iostream>

int main() {
    int M;
    std::cin >> M;
    
    // Calculate the number of hours until New Year at M o'clock on 30th, December
    int hoursUntilNewYear = (24 - M) + 24 * 30;
    
    std::cout << hoursUntilNewYear << std::endl;
    
    return 0;
}
