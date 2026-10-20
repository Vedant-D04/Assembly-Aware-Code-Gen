#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    // Calculate the number of characters between the first and last character
    int count = s.length() - 2;

    // Output the abbreviation
    std::cout << s[0] << count << s[s.length() - 1] << std::endl;

    return 0;
}
