#include <iostream>
#include <string>
#include <unordered_map>
#include <stack>

using namespace std;

int main() {
    unordered_map<string, int> atomic_weights;
    string line;
    
    // Read the atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        size_t space_pos = line.find(' ');
        string symbol = line.substr(0, space_pos);
        int weight = stoi(line.substr(space_pos + 1));
        atomic_weights[symbol] = weight;
    }
    
    // Function to parse and calculate molecular weight
    auto calculate_weight = [&]() -> string {
        stack<int> weights;
        string formula;
        getline(cin, formula);
        
        if (formula.empty() || formula == "0") return "";
        
        for (size_t i = 0; i < formula.size(); ++i) {
            if (isalpha(formula[i])) {
                string symbol;
                if (isupper(formula[i])) {
                    symbol += formula[i];
                    if (i + 1 < formula.size() && islower(formula[i + 1])) {
                        symbol += formula[i + 1];
                        ++i;
                    }
                }
                if (atomic_weights.find(symbol) != atomic_weights.end()) {
                    weights.push(atomic_weights[symbol]);
                } else {
                    return "UNKNOWN";
                }
            } else if (formula[i] == '(') {
                weights.push(-1); // Mark the start of a group
            } else if (formula[i] == ')') {
                int group_weight = 0;
                while (weights.top() != -1) {
                    group_weight += weights.top();
                    weights.pop();
                }
                weights.pop(); // Remove the -1 marker
                if (i + 1 < formula.size() && isdigit(formula[i + 1])) {
                    int multiplier = 0;
                    while (i + 1 < formula.size() && isdigit(formula[i + 1])) {
                        multiplier = multiplier * 10 + (formula[++i] - '0');
                    }
                    group_weight *= multiplier;
                }
                weights.push(group_weight);
            }
        }
        
        int total_weight = 0;
        while (!weights.empty()) {
            total_weight += weights.top();
            weights.pop();
        }
        
        return to_string(total_weight);
    };
    
    // Process each molecular formula
    string result;
    while ((result = calculate_weight()) != "") {
        cout << result << endl;
    }
    
    return 0;
}
