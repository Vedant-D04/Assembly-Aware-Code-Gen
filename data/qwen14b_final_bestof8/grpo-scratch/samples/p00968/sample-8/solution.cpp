#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

struct Item {
    bool isNumber;
    std::string value;

    Item(bool num, const std::string& val) : isNumber(num), value(val) {}

    bool operator<(const Item& other) const {
        if (isNumber != other.isNumber) {
            return isNumber < other.isNumber;
        }
        if (isNumber) {
            return std::stoi(value) < std::stoi(other.value);
        }
        return value < other.value;
    }
};

std::vector<Item> parseFileName(const std::string& fileName) {
    std::vector<Item> items;
    std::string current;
    for (char c : fileName) {
        if (current.empty() || isDigit(c) == isDigit(current[0])) {
            current += c;
        } else {
            items.emplace_back(isDigit(current[0]), current);
            current = c;
        }
    }
    if (!current.empty()) {
        items.emplace_back(isDigit(current[0]), current);
    }
    return items;
}

int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> fileNames(n + 1);
    for (int i = 0; i <= n; ++i) {
        std::cin >> fileNames[i];
    }

    auto referenceItems = parseFileName(fileNames[0]);
    for (int i = 1; i <= n; ++i) {
        auto currentItems = parseFileName(fileNames[i]);
        if (referenceItems.size() > currentItems.size()) {
            std::cout << "-" << std::endl;
            continue;
        }
        bool comesBefore = false;
        for (size_t j = 0; j < referenceItems.size(); ++j) {
            if (referenceItems[j] < currentItems[j]) {
                comesBefore = true;
                break;
            } else if (currentItems[j] < referenceItems[j]) {
                comesBefore = false;
                break;
            }
        }
        std::cout << (comesBefore ? "-" : "+") << std::endl;
    }

    return 0;
}
