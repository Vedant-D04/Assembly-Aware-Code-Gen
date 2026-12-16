#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    int n = s.length();
    int left = 0;
    int right = n - 1;
    int hugs = 0;

    while (left < right) {
        if (s[left] != s[right]) {
            hugs++;
        }
        left++;
        right--;
    }

    std::cout << hugs << std::endl;

    return 0;
}
