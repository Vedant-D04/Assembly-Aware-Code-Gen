#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

enum ItemType { LETTER, NUMBER };

struct Item {
    ItemType type;
    std::string value;

    bool operator<(const Item& other) const {
        if (type == LETTER && other.type == LETTER) {
            return value < other.value;
        }
        if (type == NUMBER && other.type == NUMBER) {
            return std::stoi(value) < std::stoi(other.value);
        }
        return type == NUMBER;
    }
};

std::vector<Item> parse(const std::string& s) {
    std::vector<Item> items;
    for (size_t i = 0; i < s.size(); ++i) {
        if (isdigit(s[i])) {
            size_t j = i;
            while (j < s.size() && isdigit(s[j])) {
                ++j;
            }
            items.push_back({NUMBER, s.substr(i, j - i)});
            i = j - 1;
        } else {
            items.push_back({LETTER, std::string(1, s[i])});
        }
    }
    return items;
}

int main() {
    int n;
    std::cin >> n;
    std::string s0;
    std::cin >> s0;
    auto base = parse(s0);

    for (int i = 0; i < n; ++i) {
        std::string si;
        std::cin >> si;
        auto current = parse(si);

        int cmp = 0;
        for (size_t j = 0; j < std::min(base.size(), current.size()); ++j) {
            if (base[j] != current[j]) {
                cmp = base[j] < current[j] ? 1 : -1;
                break;
            }
        }
        if (cmp == 0) {
            cmp = base.size() > current.size() ? -1 : 1;
        }

        std::cout << (cmp <= 0 ? "-" : "+") << "\n";
    }

    return 0;
}
