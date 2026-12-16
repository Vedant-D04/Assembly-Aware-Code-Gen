#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string T, P;
    std::cin >> T >> P;
    if (T.size() < P.size()) return 0;

    for (size_t i = 0; i <= T.size() - P.size(); ++i) {
        if (std::equal(P.begin(), P.end(), T.begin() + i)) {
            std::cout << i << '\n';
        }
    }
}
