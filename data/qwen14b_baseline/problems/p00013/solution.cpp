#include <iostream>
#include <stack>

int main() {
    std::stack<int> rail;
    int carNumber;

    while (std::cin >> carNumber) {
        if (carNumber == 0) {
            if (!rail.empty()) {
                std::cout << rail.top() << std::endl;
                rail.pop();
            }
        } else {
            rail.push(carNumber);
        }
    }

    return 0;
}
