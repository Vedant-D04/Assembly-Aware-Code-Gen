#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;
    std::string S;
    std::cin >> S;

    if (N % 2 == 0) {
        std::string firstHalf = S.substr(0, N / 2);
        std::string secondHalf = S.substr(N / 2, N / 2);
        if (firstHalf == secondHalf) {
            std::cout << "Yes" << std::endl;
        } else {
            std::cout << "No" << std::endl;
        }
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}
