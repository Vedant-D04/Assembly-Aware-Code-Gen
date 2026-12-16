#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;
    std::string buf;

    // Read the number of datasets
    std::getline(std::cin, buf); // Consume the newline left in the buffer

    for(int i = 0; i < n; ++i) {
        std::getline(std::cin, buf);
        size_t pos = 0;
        while((pos = buf.find("Hoshino", pos)) != std::string::npos) {
            buf.replace(pos, 7, "Hoshina");
            pos += 7;
        }
        std::cout << buf << '\n';
    }

    return 0;
}
