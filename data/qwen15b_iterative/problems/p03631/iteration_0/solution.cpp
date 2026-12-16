#include <iostream>

int main() {
    int N;
    std::cin >> N;

    // Check if the number is a palindrome
    bool isPalindrome = (N / 100 == N % 10);

    if (isPalindrome) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}
