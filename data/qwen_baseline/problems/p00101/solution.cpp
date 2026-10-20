#include <iostream>
#include <string>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::cin.ignore();
    while(n--) {
        std::string s;
        std::getline(std::cin, s);
        size_t pos = 0;
        while((pos = s.find("Hoshino", pos)) != std::string::npos) {
            s.replace(pos, 7, "Hoshina");
            pos += 7;
        }
        std::cout << s << '\n';
    }
}
