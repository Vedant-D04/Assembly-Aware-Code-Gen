#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string s;
    std::cin >> s;
    
    int n = s.size();
    int operations = 0;
    
    // Check if we can make the string a palindrome by inserting characters
    for (int i = 0; i < n / 2; ++i) {
        if (s[i] != s[n - i - 1]) {
            operations++;
        }
    }
    
    // If operations is equal to half the length of the string, it means we can make it a palindrome
    if (operations == n / 2) {
        std::cout << operations;
    } else {
        std::cout << -1;
    }
    
    return 0;
}
