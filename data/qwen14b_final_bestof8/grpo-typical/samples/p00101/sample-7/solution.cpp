#include <iostream>
#include <string>

int main() {
    int n;
    std::string buf;

    std::cin >> n;
    std::getline(std::cin, buf); // Read the newline left after reading the integer

    for(int i = 0; i < n; ++i) {
        std::getline(std::cin, buf);
        size_t pos = buf.find("Hoshino");
        while(pos != std::string::npos) {
            buf.replace(pos, 7, "Hoshina");
            pos = buf.find("Hoshino", pos + 7);
        }
        std::cout << buf << '\n';
    }

    return 0;
}
