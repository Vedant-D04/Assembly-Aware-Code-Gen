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
        if (type == LETTER && other.type == NUMBER) return true;
        if (type == NUMBER && other.type == LETTER) return false;
        if (type == LETTER) return value < other.value;
        return std::stoi(value) < std::stoi(other.value);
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
            items.push_back({NUMBER, fileName.substr(i, j - i)});
            i = j - 1;
        } else {
            items.push_back({LETTER, std::string(1, fileName[i])});
        }
    }
    return items;
}

bool shouldComeBefore(const std::string& s0, const std::string& s1) {
    auto items0 = parseFileName(s0);
    auto items1 = parseFileName(s1);

    size_t minSize = std::min(items0.size(), items1.size());
    for (size_t i = 0; i < minSize; ++i) {
        if (items0[i] != items1[i]) {
            return items1[i] < items0[i];
        }
    }
    return items1.size() < items0.size();
}

int main() {
    int n;
    std::cin >> n;
    std::string s0;
    std::cin >> s0;
    std::vector<std::string> filenames(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> filenames[i];
    }

    for (const auto& filename : filenames) {
        if (shouldComeBefore(s0, filename)) {
            std::cout << "-";
        } else {
            std::cout << "+";
        }
        std::cout << "\n";
    }

    return 0;
}
