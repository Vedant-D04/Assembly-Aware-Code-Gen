#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>

int main() {
    std::unordered_map<std::string, int> atomic_weights;
    std::string line;

    // Read atomic weights
    while (std::getline(std::cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        size_t space_pos = line.find(' ');
        std::string symbol = line.substr(0, space_pos);
        int weight = std::stoi(line.substr(space_pos + 1));
        atomic_weights[symbol] = weight;
    }

    // Process molecular formulas
    while (std::getline(std::cin, line)) {
        if (line == "0") break;
        bool unknown = false;
        int weight = 0;
        for (size_t i = 0; i < line.size(); ++i) {
            if (std::isalpha(line[i])) {
                std::string symbol;
                if (std::isupper(line[i])) {
                    symbol += line[i];
                    if (i + 1 < line.size() && std::islower(line[i + 1])) {
                        symbol += line[i + 1];
                        ++i;
                    }
                }
                auto it = atomic_weights.find(symbol);
                if (it == atomic_weights.end()) {
                    unknown = true;
                    break;
                }
                weight += it->second;
                if (i + 1 < line.size() && std::isdigit(line[i + 1])) {
                    size_t j = i + 1;
                    while (j < line.size() && std::isdigit(line[j])) ++j;
                    int count = std::stoi(line.substr(i + 1, j - (i + 1)));
                    weight += (count - 1) * it->second;
                    i = j - 1;
                }
            } else if (line[i] == '(') {
                int depth = 1;
                size_t start = i + 1;
                while (depth > 0) {
                    ++i;
                    if (line[i] == '(') ++depth;
                    else if (line[i] == ')') --depth;
                }
                std::string sub_formula = line.substr(start, i - start);
                int sub_weight = 0;
                for (size_t j = 0; j < sub_formula.size(); ++j) {
                    if (std::isalpha(sub_formula[j])) {
                        std::string symbol;
                        if (std::isupper(sub_formula[j])) {
                            symbol += sub_formula[j];
                            if (j + 1 < sub_formula.size() && std::islower(sub_formula[j + 1])) {
                                symbol += sub_formula[j + 1];
                                ++j;
                            }
                        }
                        auto it = atomic_weights.find(symbol);
                        if (it == atomic_weights.end()) {
                            unknown = true;
                            break;
                        }
                        sub_weight += it->second;
                        if (j + 1 < sub_formula.size() && std::isdigit(sub_formula[j + 1])) {
                            size_t k = j + 1;
                            while (k < sub_formula.size() && std::isdigit(sub_formula[k])) ++k;
                            int count = std::stoi(sub_formula.substr(j + 1, k - (j + 1)));
                            sub_weight += (count - 1) * it->second;
                            j = k - 1;
                        }
                    }
                }
                if (unknown) break;
                if (i + 1 < line.size() && std::isdigit(line[i + 1])) {
                    size_t j = i + 1;
                    while (j < line.size() && std::isdigit(line[j])) ++j;
                    int count = std::stoi(line.substr(i + 1, j - (i + 1)));
                    weight += (count - 1) * sub_weight;
                    i = j - 1;
                } else {
                    weight += sub_weight;
                }
            }
        }
        if (unknown) std::cout << "UNKNOWN\n";
        else std::cout << weight << "\n";
    }

    return 0;
}
