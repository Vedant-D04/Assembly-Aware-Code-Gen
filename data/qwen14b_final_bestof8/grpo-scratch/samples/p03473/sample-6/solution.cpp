#include <iostream>

int main() {
    int M;
    std::cin >> M;
    
    // Calculate the number of hours until New Year's Day at M o'clock on December 30th
    int hours_until_new_year = (24 - M) + 24;
    
    std::cout << hours_until_new_year << std::endl;
    
    return 0;
}
