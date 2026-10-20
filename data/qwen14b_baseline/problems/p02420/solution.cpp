#include <iostream>
#include <string>
#include <vector>

std::string shuffleDeck(const std::string& deck, const std::vector<int>& shuffles) {
    std::string result = deck;
    for (int h : shuffles) {
        std::string bottom = result.substr(0, h);
        std::string top = result.substr(h);
        result = top + bottom;
    }
    return result;
}

int main() {
    std::string deck;
    while (std::cin >> deck && deck != "-") {
        int m;
        std::cin >> m;
        std::vector<int> shuffles(m);
        for (int i = 0; i < m; ++i) {
            std::cin >> shuffles[i];
        }
        std::cout << shuffleDeck(deck, shuffles) << std::endl;
    }
    return 0;
}
