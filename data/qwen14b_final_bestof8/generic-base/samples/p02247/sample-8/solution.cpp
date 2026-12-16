#include <iostream>
#include <string>

int main() {
    std::string T, P;
    std::cin >> T >> P;

    for (size_t i = 0; i <= T.size() - P.size(); ++i) {
        if (T.substr(i, P.size()) == P) {
            std::cout << i << '\n';
        }
    }

    return 0;
}
