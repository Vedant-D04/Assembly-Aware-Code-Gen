#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string S;
    std::cin >> S;

    std::string reversed_S = S;
    std::reverse(reversed_S.begin(), reversed_S.end());

    for (char& c : reversed_S) {
        if (c == 'b') c = 'd';
        else if (c == 'd') c = 'b';
        else if (c == 'p') c = 'q';
        else if (c == 'q') c = 'p';
    }

    if (reversed_S == S) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}
