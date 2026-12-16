#include <iostream>
#include <unordered_map>
#include <string>

int main() {
    std::unordered_map<std::string, int> atomic_weights;
    std::string line;
    
    // Read atomic weights
    while (std::getline(std::cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        size_t space_pos = line.find(' ');
        atomic_weights[line.substr(0, space_pos)] = std::stoi(line.substr(space_pos + 1));
    }
    
    // Process molecular formulas
    while (std::getline(std::cin, line)) {
        if (line == "0") break;
        
        int weight = 0;
        size_t i = 0;
        while (i < line.size()) {
            if (line[i] == '(') {
                int j = i + 1, open = 1;
                while (open > 0) {
                    if (line[j] == '(') open++;
                    else if (line[j] == ')') open--;
                    j++;
                }
                std::string sub_formula = line.substr(i + 1, j - i - 2);
                int repeat = 0;
                while (j < line.size() && std::isdigit(line[j])) {
                    repeat = repeat * 10 + (line[j] - '0');
                    j++;
                }
                weight += parse(sub_formula, atomic_weights) * repeat;
                i = j;
            } else {
                std::string atom;
                if (i + 1 < line.size() && std::islower(line[i + 1])) {
                    atom = line.substr(i, 2);
                    i += 2;
                } else {
                    atom = line.substr(i, 1);
                    i += 1;
                }
                if (atomic_weights.find(atom) != atomic_weights.end()) {
                    weight += atomic_weights[atom];
                } else {
                    std::cout << "UNKNOWN\n";
                    goto next_formula;
                }
            }
        }
        std::cout << weight << "\n";
next_formula:;
    }
    
    return 0;
}
