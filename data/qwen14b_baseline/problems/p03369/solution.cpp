#include <iostream>
#include <string>

int main() {
    std::string S;
    std::cin >> S;

    int price = 700;
    for (char c : S) {
        if (c == 'o') {
            price += 100;
        }
    }

    std::cout << price << std::endl;
    return 0;
}
