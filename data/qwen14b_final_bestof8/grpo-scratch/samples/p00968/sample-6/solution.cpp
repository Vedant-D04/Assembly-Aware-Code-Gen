#include <iostream>
#include <vector>
#include <string>
#include <cctype>

enum class ItemType {
    Letter,
    Number
};

struct Item {
    ItemType type;
    std::string value;

    bool operator<(const Item& other) const {
        if (type != other.type) {
            return type == ItemType::Number;
        }
        if (type == ItemType::Letter) {
            return value < other.value;
        }
        // Convert number items to integers for comparison
        int num1 = std::stoi(value);
        int num2 = std::stoi(other.value);
        return num1 < num2;
    }

    bool operator>(const Item& other) const {
        return other < *this;
    }

    bool operator==(const Item& other) const {
        return type == other.type && value == other.value;
    }
};

std::vector<Item> parseFileName(const std::string& fileName) {
    std::vector<Item> items;
    std::string current;
    for (char ch : fileName) {
        if (std::isdigit(ch)) {
            if (!current.empty() && !std::isdigit(current[0])) {
                items.push_back({ItemType::Letter, current});
                current.clear();
            }
            current += ch;
        } else {
            if (!current.empty() && std::isdigit(current[0])) {
                items.push_back({ItemType::Number, current});
                current.clear();
            }
            current += ch;
        }
    }
    if (!current.empty()) {
        if (std::isdigit(current[0])) {
            items.push_back({ItemType::Number, current});
        } else {
            items.push_back({ItemType::Letter, current});
        }
    }
    return items;
}

int main() {
    int n;
    std::cin >> n;
    std::string s0;
    std::cin >> s0;
    std::vector<std::string> fileNames(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> fileNames[i];
    }

    auto s0Items = parseFileName(s0);

    for (const auto& fileName : fileNames) {
        auto items = parseFileName(fileName);
        bool comesBefore = true;
        for (size_t i = 0; i < s0Items.size() || i < items.size(); ++i) {
            if (i >= items.size()) {
                comesBefore = false;
                break;
            }
            if (i >= s0Items.size()) {
                comesBefore = true;
                break;
            }
            if (items[i] < s0Items[i]) {
                comesBefore = true;
                break;
            }
            if (items[i] > s0Items[i]) {
                comesBefore = false;
                break;
            }
        }
        std::cout << (comesBefore ? "-" : "+") << std::endl;
    }

    return 0;
}
