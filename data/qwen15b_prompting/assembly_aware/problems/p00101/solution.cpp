#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;

    while (n--) {
        std::string s;
        std::getline(std::cin, s);

        size_t pos = 0;
        while ((pos = s.find("Hoshino", pos)) != std::string::npos) {
            s.replace(pos, 6, "Hoshina");
            pos += 6; // Move past the replaced part
        }

        std::cout << s << std::endl;
    }

    return 0;
}
