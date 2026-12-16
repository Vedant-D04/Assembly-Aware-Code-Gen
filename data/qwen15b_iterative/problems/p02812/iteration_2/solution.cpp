#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;
    std::string s;
    std::cin >> s;

    int count = 0;
    for (int i = 0; i <= n - 3; ++i) {
        if (s.substr(i, 3) == "ABC") {
            ++count;
        }
    }

    std::cout << count << std::endl;

    return 0;
}
