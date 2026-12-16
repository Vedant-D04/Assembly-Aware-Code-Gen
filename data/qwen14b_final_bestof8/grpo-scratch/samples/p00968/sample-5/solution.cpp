#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

enum ItemType {
    LETTER,
    NUMBER
};

struct Item {
    ItemType type;
    std::string value;

    bool operator<(const Item& other) const {
        if (type == LETTER && other.type == LETTER) {
            return value < other.value;
        }
        if (type == NUMBER && other.type == NUMBER) {
            return std::stoll(value) < std::stoll(other.value);
        }
        return type == NUMBER;
    }
};

std::vector<Item> parseFileName(const std::string& fileName) {
    std::vector<Item> items;
    std::string current;
    for (char c : fileName) {
        if (isdigit(c)) {
            if (!current.empty() && !isdigit(current[0])) {
                items.push_back({LETTER, current});
                current.clear();
            }
            current += c;
        } else {
            if (!current.empty() && isdigit(current[0])) {
                items.push_back({NUMBER, current});
                current.clear();
            }
            current += c;
        }
    }
    if (!current.empty()) {
        items.push_back(isdigit(current[0]) ? Item{NUMBER, current} : Item{LETTER, current});
    }
    return items;
}

int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> fileNames(n + 1);
    for (auto& fileName : fileNames) {
        std::cin >> fileName;
    }

    auto s0 = parseFileName(fileNames[0]);

    for (int i = 1; i <= n; ++i) {
        auto si = parseFileName(fileNames[i]);
        if (si < s0 || si == s0) {
            std::cout << "-";
        } else {
            std::cout << "+";
        }
        std::cout << "\n";
    }

    return 0;
}
