#include <iostream>
#include <string>
#include <unordered_map>
#include <stack>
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
    auto calculate_weight = [&atomic_weights](const string& formula) -> string {
        stack<int> weights;
        int current_weight = 0;
        int repeat_count = 0;
        bool in_repeat = false;
        
        for (size_t i = 0; i < formula.size(); ++i) {
            char ch = formula[i];
            
            if (isupper(ch)) {
                // Start of a new atomic symbol
                if (current_weight > 0) weights.push(current_weight);
                current_weight = 0;
                size_t j = i + 1;
                while (j < formula.size() && islower(formula[j])) ++j;
                string symbol = formula.substr(i, j - i);
                if (atomic_weights.find(symbol) != atomic_weights.end()) {
                    current_weight += atomic_weights[symbol];
                } else {
                    return "UNKNOWN";
                }
                i = j - 1;
            } else if (isdigit(ch)) {
                // Part of a repeat count
                repeat_count = repeat_count * 10 + (ch - '0');
                in_repeat = true;
            } else if (ch == '(') {
                // Start of a sub-formula
                if (current_weight > 0) weights.push(current_weight);
                current_weight = 0;
            } else if (ch == ')') {
                // End of a sub-formula
                if (current_weight > 0) weights.push(current_weight);
                current_weight = 0;
                while (!weights.empty()) {
                    int top = weights.top();
                    weights.pop();
                    if (repeat_count > 0) {
                        current_weight += top * repeat_count;
                    } else {
                        current_weight += top;
                    }
                }
                repeat_count = 0;
                in_repeat = false;
            }
        }
        
        if (current_weight > 0) weights.push(current_weight);
        while (!weights.empty()) {
            current_weight += weights.top();
            weights.pop();
        }
        
        return to_string(current_weight);
    };
    
    // Read and process each molecular formula
    while (getline(cin, line)) {
        if (line == "0") break;
        cout << calculate_weight(line) << endl;
    }
    
    return 0;
}
