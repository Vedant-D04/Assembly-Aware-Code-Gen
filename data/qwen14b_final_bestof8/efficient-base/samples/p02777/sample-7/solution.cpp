#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string S, T, U;
    int A, B;

    std::cin >> S >> T;
    std::cin >> A >> B;
    std::cin >> U;

    if (S == U) {
        --A;
    } else {
        --B;
    }

    std::cout << A << ' ' << B << '\n';

    return 0;
}
