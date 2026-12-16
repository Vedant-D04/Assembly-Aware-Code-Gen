#include <iostream>

int main() {
    int M;
    std::cin >> M;
    
    // Calculate the hours until New Year at M o'clock on 30th, December
    int hours_until_new_year = (24 - M) + 24;
    
    std::cout << hours_until_new_year << std::endl;
    
    return 0;
}
