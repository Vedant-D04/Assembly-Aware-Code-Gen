#include <iostream>
#include <string>

int main() {
    std::string S, T;
    int A, B;
    std::string U;

    std::cin >> S >> T;
    std::cin >> A >> B;
    std::cin >> U;

    int resultA = A, resultB = B;

    if (U == S) {
        resultA--;
    } else {
        resultB--;
    }

    std::cout << resultA << " " << resultB << '\n';

    return 0;
}
