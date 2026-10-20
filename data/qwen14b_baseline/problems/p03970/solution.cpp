#include <iostream>
#include <string>

int main() {
    std::string target = "CODEFESTIVAL2016";
    std::string S;
    std::cin >> S;

    int count = 0;
    for (size_t i = 0; i < S.length(); ++i) {
        if (S[i] != target[i]) {
            ++count;
        }
    }

    std::cout << count << std::endl;
    return 0;
}
