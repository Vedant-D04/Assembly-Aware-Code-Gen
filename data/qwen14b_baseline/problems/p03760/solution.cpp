#include <iostream>
#include <string>

int main() {
    std::string O, E;
    std::cin >> O >> E;

    int lenO = O.length();
    int lenE = E.length();
    int lenOriginal = lenO + lenE;

    std::string originalPassword(lenOriginal, ' ');

    for (int i = 0; i < lenO; ++i) {
        originalPassword[2 * i] = O[i];
    }

    for (int i = 0; i < lenE; ++i) {
        originalPassword[2 * i + 1] = E[i];
    }

    std::cout << originalPassword << std::endl;

    return 0;
}
