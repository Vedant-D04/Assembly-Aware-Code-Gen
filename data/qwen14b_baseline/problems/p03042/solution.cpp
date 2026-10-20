#include <iostream>
#include <string>

int main() {
    std::string S;
    std::cin >> S;

    int yy = std::stoi(S.substr(0, 2));
    int mm = std::stoi(S.substr(2, 2));

    bool isYYMM = (mm >= 1 && mm <= 12);
    bool isMMYY = (yy >= 1 && yy <= 12);

    if (isYYMM && isMMYY) {
        std::cout << "AMBIGUOUS" << std::endl;
    } else if (isYYMM) {
        std::cout << "YYMM" << std::endl;
    } else if (isMMYY) {
        std::cout << "MMYY" << std::endl;
    } else {
        std::cout << "NA" << std::endl;
    }

    return 0;
}
