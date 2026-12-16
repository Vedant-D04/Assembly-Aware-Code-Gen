#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string s;
    std::cin >> s;

    int n = s.length();
    int count = 0;

    // Count the number of mismatches between the original string and its reverse
    for (int i = 0; i < n / 2; ++i) {
        if (s[i] != s[n - i - 1]) {
            count++;
        }
    }

    // If the length of the string is odd, add one more hug for the middle character
    if (n % 2 == 1) {
        count++;
    }

    std::cout << count << std::endl;

    return 0;
}
