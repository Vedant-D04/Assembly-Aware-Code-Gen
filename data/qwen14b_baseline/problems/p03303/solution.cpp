#include <iostream>
#include <string>

int main() {
    std::string S;
    int w;
    std::cin >> S >> w;

    std::string result;
    for (size_t i = 0; i < S.length(); i += w) {
        result += S[i];
    }

    std::cout << result << std::endl;
    return 0;
}
