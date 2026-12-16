#include <iostream>
#include <cassert>

bool is_palindrome(int num) {
    int reversed_num = 0;
    int original_num = num;

    while (num > 0) {
        reversed_num = reversed_num * 10 + num % 10;
        num /= 10;
    }

    return original_num == reversed_num;
}

int main() {
    assert(is_palindrome(575) == true);
    assert(is_palindrome(123) == false);
    assert(is_palindrome(812) == false);

    int N;
    std::cin >> N;

    if (is_palindrome(N)) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}
