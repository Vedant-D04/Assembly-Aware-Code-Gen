#include <iostream>
#include <string>
#include <unordered_map>
#include <stack>
#include <cctype>

using namespace std;

int main() {
    unordered_map<string, int> atomicWeights;
    string line;
    
    // Read the atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        int pos = line.find(' ');
        string symbol = line.substr(0, pos);
        int weight = stoi(line.substr(pos + 1));
        atomicWeights[symbol] = weight;
    }
    
    // Function to parse and calculate the molecular weight
    auto calculateWeight = [&atomicWeights](const string& formula) -> string {
        stack<int> weights;
        stack<int> counts;
        int i = 0;
        int n = formula.size();
        
        while (i < n) {
            if (isalpha(formula[i])) {
                string symbol;
                if (isupper(formula[i])) {
                    symbol += formula[i++];
                    if (i < n && islower(formula[i])) symbol += formula[i++];
                }
                if (atomicWeights.find(symbol) == atomicWeights.end()) return "UNKNOWN";
                weights.push(atomicWeights[symbol]);
                counts.push(1);
            } else if (formula[i] == '(') {
                weights.push(0);
                counts.push(0);
                i++;
            } else if (formula[i] == ')') {
                int subWeight = 0;
                int subCount = 0;
                while (!weights.empty() && weights.top() != 0) {
                    subWeight += weights.top() * counts.top();
                    subCount += counts.top();
                    weights.pop();
                    counts.pop();
                }
                weights.pop(); // Remove the 0 marker
                counts.pop();
                
                i++;
                if (i < n && isdigit(formula[i])) {
                    int num = 0;
                    while (i < n && isdigit(formula[i])) {
                        num = num * 10 + (formula[i] - '0');
                        i++;
                    }
                    weights.push(subWeight * num);
                    counts.push(subCount * num);
                } else {
                    weights.push(subWeight);
                    counts.push(subCount);
                }
            }
        }
        
        int totalWeight = 0;
        while (!weights.empty()) {
            totalWeight += weights.top() * counts.top();
            weights.pop();
            counts.pop();
        }
        
        return to_string(totalWeight);
    };
    
    // Read and process each molecular formula
    while (getline(cin, line)) {
        if (line == "0") break;
        cout << calculateWeight(line) << endl;
    }
    
    return 0;
}
