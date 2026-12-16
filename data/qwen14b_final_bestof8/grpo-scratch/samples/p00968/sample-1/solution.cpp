#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

enum class ItemType {
    LETTER,
    NUMBER
};

struct Item {
    ItemType type;
    std::string value;

    bool operator<(const Item& other) const {
        if (type == other.type) {
            if (type == ItemType::LETTER) {
                return value < other.value;
            } else {
                return std::stoi(value) < std::stoi(other.value);
            }
        }
        return type == ItemType::NUMBER;
    }
};

std::vector<Item> parseFileName(const std::string& fileName) {
    std::vector<Item> items;
    for (size_t i = 0; i < fileName.size(); ++i) {
        if (isdigit(fileName[i])) {
            size_t j = i;
            while (j < fileName.size() && isdigit(fileName[j])) {
                ++j;
            }
            items.push_back({ItemType::NUMBER, fileName.substr(i, j - i)});
            i = j - 1;
        } else {
            items.push_back({ItemType::LETTER, std::string(1, fileName[i])});
        }
    }
    return items;
}

int main() {
    int n;
    std::cin >> n;
    std::string s0;
    std::cin.ignore();
    std::getline(std::cin, s0);
    std::vector<std::string> fileNames(n);
    for (auto& fileName : fileNames) {
        std::getline(std::cin, fileName);
    }

    auto s0Items = parseFileName(s0);

    for (const auto& fileName : fileNames) {
        auto items = parseFileName(fileName);
        if (items < s0Items) {
            std::cout << "-";
        } else {
            std::cout << "+";
        }
        std::cout << std::endl;
    }

    return 0;
}
