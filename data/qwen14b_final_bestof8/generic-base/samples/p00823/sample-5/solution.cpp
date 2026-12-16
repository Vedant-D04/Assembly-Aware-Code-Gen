#include <iostream>
#include <unordered_map>
#include <string>

int main() {
    std::unordered_map<std::string, int> atomic_weights;
    std::string line;

    // Read the atomic table
    while (std::getline(std::cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        size_t pos = line.find(' ');
        std::string symbol = line.substr(0, pos);
        int weight = std::stoi(line.substr(pos + 1));
        atomic_weights[symbol] = weight;
    }

    // Process each molecular formula
    while (std::getline(std::cin, line)) {
        if (line == "0") break;
        int weight = 0;
        size_t i = 0;
        bool valid = true;

        while (i < line.size()) {
            if (line[i] == '(') {
                int depth = 1;
                size_t start = i + 1;
                while (depth > 0) {
                    ++i;
                    if (line[i] == '(') ++depth;
                    else if (line[i] == ')') --depth;
                }
                std::string sub_formula = line.substr(start, i - start);
                int repeat = 0;
                while (i + 1 < line.size() && std::isdigit(line[i + 1])) {
                    repeat = repeat * 10 + (line[++i] - '0');
                }
                if (repeat == 0) repeat = 1;
                for (size_t j = 0; j < repeat; ++j) {
                    size_t k = 0;
                    while (k < sub_formula.size()) {
                        if (sub_formula[k] >= 'A' && sub_formula[k] <= 'Z') {
                            std::string atom(1, sub_formula[k]);
                            if (k + 1 < sub_formula.size() && sub_formula[k + 1] >= 'a' && sub_formula[k + 1] <= 'z') {
                                atom += sub_formula[k + 1];
                                ++k;
                            }
                            auto it = atomic_weights.find(atom);
                            if (it == atomic_weights.end()) {
                                valid = false;
                                break;
                            }
                            weight += it->second;
                        }
                        ++k;
                    }
                    if (!valid) break;
                }
            } else if (line[i] >= 'A' && line[i] <= 'Z') {
                std::string atom(1, line[i]);
                if (i + 1 < line.size() && line[i + 1] >= 'a' && line[i + 1] <= 'z') {
                    atom += line[++i];
                }
                auto it = atomic_weights.find(atom);
                if (it == atomic_weights.end()) {
                    valid = false;
                    break;
                }
                weight += it->second;
            }
            ++i;
        }

        if (valid) std::cout << weight << '\n';
        else std::cout << "UNKNOWN\n";
    }

    return 0;
}
