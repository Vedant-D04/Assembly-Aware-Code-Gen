#include <iostream>
#include <vector>
#include <string>
#include <cctype>

struct Item {
    bool is_digit;
    std::string value;

    Item(bool d, const std::string& v) : is_digit(d), value(v) {}

    bool operator<(const Item& other) const {
        if (is_digit != other.is_digit) return is_digit < other.is_digit;
        if (is_digit) return std::stoi(value) < std::stoi(other.value);
        return value < other.value;
    }
};

std::vector<Item> parse(const std::string& s) {
    std::vector<Item> items;
    std::string current;
    for (char c : s) {
        if (std::isdigit(c)) {
            if (!current.empty() && !std::isdigit(current[0])) {
                items.emplace_back(false, current);
                current.clear();
            }
            current += c;
        } else {
            if (!current.empty() && std::isdigit(current[0])) {
                items.emplace_back(true, current);
                current.clear();
            }
            current += c;
        }
    }
    if (!current.empty()) {
        items.emplace_back(std::isdigit(current[0]), current);
    }
    return items;
}

int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> filenames(n + 1);
    for (int i = 0; i <= n; ++i) {
        std::cin >> filenames[i];
    }

    auto s0_items = parse(filenames[0]);
    for (int i = 1; i <= n; ++i) {
        auto items = parse(filenames[i]);
        bool comes_before = false;
        for (size_t j = 0; j < items.size() && j < s0_items.size(); ++j) {
            if (items[j] < s0_items[j]) {
                comes_before = true;
                break;
            } else if (s0_items[j] < items[j]) {
                break;
            }
        }
        if (!comes_before && items.size() < s0_items.size()) {
            comes_before = true;
        }
        std::cout << (comes_before ? '-' : '+') << '\n';
    }

    return 0;
}
