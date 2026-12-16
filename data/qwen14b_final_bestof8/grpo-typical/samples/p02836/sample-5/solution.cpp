#include <iostream>
#include <string>

int main() {
    std::string S;
    std::cin >> S;

    int hug = 0;
    for (int i = 0, n = S.size(); i < n / 2; ++i) {
        if (S[i] != S[n - 1 - i]) {
            ++hug;
        }
    }

    std::cout << hug << '\n';
}
