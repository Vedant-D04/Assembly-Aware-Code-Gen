#include <iostream>
#include <unordered_map>
#include <stack>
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
    auto calculate_weight = [&] (const string& formula) -> string {
        stack<int> weights;
        int current_weight = 0;
        string current_symbol = "";
        
        for (int i = 0; i < formula.size(); ++i) {
            char c = formula[i];
            
            if (isupper(c)) {
                if (!current_symbol.empty()) {
                    weights.push(current_weight);
                    current_weight = 0;
                    current_symbol.clear();
                }
                current_symbol += c;
            } else if (islower(c)) {
                current_symbol += c;
            } else if (isdigit(c)) {
                int count = 0;
                while (i < formula.size() && isdigit(formula[i])) {
                    count = count * 10 + (formula[i] - '0');
                    ++i;
                }
                --i;
                if (atomic_weights.find(current_symbol) == atomic_weights.end()) {
                    return "UNKNOWN";
                }
                current_weight += atomic_weights[current_symbol] * count;
                current_symbol.clear();
            } else if (c == '(') {
                if (!current_symbol.empty()) {
                    weights.push(current_weight);
                    current_weight = 0;
                    current_symbol.clear();
                }
                weights.push(-1); // Marker for (
            } else if (c == ')') {
                if (!current_symbol.empty()) {
                    if (atomic_weights.find(current_symbol) == atomic_weights.end()) {
                        return "UNKNOWN";
                    }
                    current_weight += atomic_weights[current_symbol];
                    current_symbol.clear();
                }
                int inside_weight = 0;
                while (weights.top() != -1) {
                    inside_weight += weights.top();
                    weights.pop();
                }
                weights.pop(); // Pop the marker (
                
                int count = 1;
                if (i + 1 < formula.size() && isdigit(formula[i + 1])) {
                    ++i;
                    while (i < formula.size() && isdigit(formula[i])) {
                        count = count * 10 + (formula[i] - '0');
                        ++i;
                    }
                    --i;
                }
                inside_weight *= count;
                weights.push(inside_weight);
            }
        }
        
        if (!current_symbol.empty()) {
            if (atomic_weights.find(current_symbol) == atomic_weights.end()) {
                return "UNKNOWN";
            }
            current_weight += atomic_weights[current_symbol];
        }
        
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
