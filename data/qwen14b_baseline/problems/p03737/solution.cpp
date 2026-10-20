#include <iostream>
#include <string>
#include <sstream>
#include <cctype>

int main() {
    std::string s1, s2, s3;
    std::cin >> s1 >> s2 >> s3;

    // Extract the first character of each word and convert it to uppercase
    char firstChar1 = std::toupper(s1[0]);
    char firstChar2 = std::toupper(s2[0]);
    char firstChar3 = std::toupper(s3[0]);

    // Print the acronym
    std::cout << firstChar1 << firstChar2 << firstChar3 << std::endl;

    return 0;
}
