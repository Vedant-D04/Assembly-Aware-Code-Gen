#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>

std::unordered_map<std::string, int> atomic_weights;

int parse_number(const std::string& formula, int& pos) {
    int num = 0;
    while (pos < formula.size() && std::isdigit(formula[pos])) {
        num = num * 10 + (formula[pos] - '0');
        ++pos;
    }
    return num == 0 ? 1 : num; // If no digits found, default to 1
}

int calculate_weight(const std::string& formula) {
    int pos = 0;
    int weight = 0;

    while (pos < formula.size()) {
        if (formula[pos] == '(') {
            ++pos;
            int sub_weight = calculate_weight(formula);
            int count = parse_number(formula, ++pos);
            weight += sub_weight * count;
        } else if (formula[pos] == ')') {
            ++pos;
            return weight;
        } else {
            std::string symbol(1, formula[pos]);
            ++pos;
            if (pos < formula.size() && std::islower(formula[pos])) {
                symbol += formula[pos];
                ++pos;
            }
            auto it = atomic_weights.find(symbol);
            if (it == atomic_weights.end()) {
                return -1; // Unknown atomic symbol
            }
            weight += it->second;
            int count = parse_number(formula, pos);
            weight += (count - 1) * it->second;
        }
    }

    return weight;
}

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "END_OF_FIRST_PART") {
            break;
        }
        size_t space_pos = line.find(' ');
        std::string symbol = line.substr(0, space_pos);
        int weight = std::stoi(line.substr(space_pos + 1));
        atomic_weights[symbol] = weight;
    }

    while (std::getline(std::cin, line)) {
        if (line == "0") {
            break;
        }
        int weight = calculate_weight(line);
        if (weight == -1) {
            std::cout << "UNKNOWN\n";
        } else {
            std::cout << weight << "\n";
        }
    }

    return 0;
}
