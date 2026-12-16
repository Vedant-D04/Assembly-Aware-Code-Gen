#include <iostream>
#include <string>

int main() {
    std::string T, P;
    std::cin >> T >> P;

    for (size_t i = 0; i <= T.length() - P.length(); ++i) {
        if (T.substr(i, P.length()) == P) {
            std::cout << i << std::endl;
        }
    }

    return 0;
}
