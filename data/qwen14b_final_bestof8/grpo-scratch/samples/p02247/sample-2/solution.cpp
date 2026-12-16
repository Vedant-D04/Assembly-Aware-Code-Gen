#include <iostream>
#include <string>

int main() {
    std::string T, P;
    std::cin >> T >> P;

    size_t pos = T.find(P);
    while (pos != std::string::npos) {
        std::cout << pos << std::endl;
        pos = T.find(P, pos + 1);
    }

    return 0;
}
