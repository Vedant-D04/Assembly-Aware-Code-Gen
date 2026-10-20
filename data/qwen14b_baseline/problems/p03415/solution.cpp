#include <iostream>
#include <string>

int main() {
    std::string row1, row2, row3;
    std::cin >> row1 >> row2 >> row3;

    // Extract the diagonal elements
    char diag1 = row1[0];
    char diag2 = row2[1];
    char diag3 = row3[2];

    // Concatenate the diagonal elements
    std::string result = {diag1, diag2, diag3};

    // Print the result
    std::cout << result << std::endl;

    return 0;
}
