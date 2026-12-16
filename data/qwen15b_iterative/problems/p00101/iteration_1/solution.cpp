#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;

    while (n--) {
        std::string text;
        std::getline(std::cin, text);

        // Replace all occurrences of "Hoshino" with "Hoshina"
        text.erase(text.begin(), std::find_if(text.begin(), text.end(), [](char c){return c == 'H';}));
        text.insert(text.begin(), "Hoshina");

        std::cout << text << std::endl;
    }

    return 0;
}
