#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>

using namespace std;

int main() {
    unordered_map<string, int> atomic_weights;
    string line;
    
    // Read the atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        int pos = line.find(' ');
        string symbol = line.substr(0, pos);
        int weight = stoi(line.substr(pos + 1));
        atomic_weights[symbol] = weight;
    }
    
    // Function to parse and calculate the molecular weight
    auto calculate_weight = [&]() -> string {
        string formula;
        getline(cin, formula);
        if (formula == "0") return "";
        
        int i = 0;
        long long weight = 0;
        while (i < formula.size()) {
            if (isupper(formula[i])) {
                string symbol(1, formula[i]);
                ++i;
                if (i < formula.size() && islower(formula[i])) {
                    symbol += formula[i];
                    ++i;
                }
                if (atomic_weights.find(symbol) == atomic_weights.end()) return "UNKNOWN";
                weight += atomic_weights[symbol];
                
                if (i < formula.size() && isdigit(formula[i])) {
                    int count = 0;
                    while (i < formula.size() && isdigit(formula[i])) {
                        count = count * 10 + (formula[i] - '0');
                        ++i;
                    }
                    weight += (count - 1) * atomic_weights[symbol];
                }
            } else if (formula[i] == '(') {
                ++i;
                int open_count = 1;
                int start = i;
                while (open_count > 0) {
                    if (formula[i] == '(') ++open_count;
                    else if (formula[i] == ')') --open_count;
                    ++i;
                }
                string sub_formula = formula.substr(start, i - start - 1);
                string sub_weight_str = calculate_weight();
                if (sub_weight_str == "UNKNOWN") return "UNKNOWN";
                int sub_weight = stoi(sub_weight_str);
                
                if (i < formula.size() && isdigit(formula[i])) {
                    int count = 0;
                    while (i < formula.size() && isdigit(formula[i])) {
                        count = count * 10 + (formula[i] - '0');
                        ++i;
                    }
                    weight += (count - 1) * sub_weight;
                } else {
                    weight += sub_weight;
                }
            }
        }
        return to_string(weight);
    };
    
    // Process each molecular formula
    while (true) {
        string result = calculate_weight();
        if (result.empty()) break;
        cout << result << endl;
    }
    
    return 0;
}
