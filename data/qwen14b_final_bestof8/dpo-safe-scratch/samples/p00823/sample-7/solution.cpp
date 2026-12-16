#include <iostream>
#include <string>
#include <unordered_map>
#include <stack>

using namespace std;

int main() {
    unordered_map<string, int> atomic_weights;
    string line;
    
    // Read atomic weights
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        int pos = line.find(' ');
        string symbol = line.substr(0, pos);
        int weight = stoi(line.substr(pos + 1));
        atomic_weights[symbol] = weight;
    }
    
    // Function to parse and calculate the molecular weight
    auto calculate_weight = [&]() -> string {
        stack<int> weights;
        string formula;
        getline(cin, formula);
        
        for (int i = 0; i < formula.size(); ++i) {
            if (isalpha(formula[i])) {
                string symbol(1, formula[i]);
                if (i + 1 < formula.size() && islower(formula[i + 1])) {
                    symbol += formula[++i];
                }
                if (atomic_weights.find(symbol) == atomic_weights.end()) return "UNKNOWN";
                weights.push(atomic_weights[symbol]);
            } else if (formula[i] == '(') {
                weights.push(0);
            } else if (formula[i] == ')') {
                int sum = 0;
                while (!weights.empty() && weights.top() != 0) {
                    sum += weights.top();
                    weights.pop();
                }
                weights.pop(); // Pop the 0
                weights.push(sum);
            } else if (isdigit(formula[i])) {
                int num = 0;
                while (i < formula.size() && isdigit(formula[i])) {
                    num = num * 10 + (formula[i] - '0');
                    ++i;
                }
                --i; // Adjust for the extra increment in the loop
                int last_weight = weights.top();
                weights.pop();
                weights.push(last_weight * num);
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
    while ((result = calculate_weight()) != "0") {
        cout << result << endl;
    }
    
    return 0;
}
