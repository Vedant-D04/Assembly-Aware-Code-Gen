#include <iostream>
#include <unordered_map>
#include <string>
#include <stack>

using namespace std;

int main() {
    unordered_map<string, int> atomicWeights;
    string line;
    
    // Reading the atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        int pos = line.find(' ');
        string symbol = line.substr(0, pos);
        int weight = stoi(line.substr(pos + 1));
        atomicWeights[symbol] = weight;
    }
    
    // Function to calculate the molecular weight
    auto calculateWeight = [&](const string& formula) -> string {
        stack<int> weights;
        stack<int> counts;
        int i = 0;
        int n = formula.size();
        
        while (i < n) {
            if (isupper(formula[i])) {
                string symbol(1, formula[i++]);
                if (i < n && islower(formula[i])) {
                    symbol += formula[i++];
                }
                if (atomicWeights.find(symbol) == atomicWeights.end()) {
                    return "UNKNOWN";
                }
                weights.push(atomicWeights[symbol]);
                counts.push(1);
            } else if (formula[i] == '(') {
                weights.push(0);
                counts.push(0);
                i++;
            } else if (formula[i] == ')') {
                i++;
                int count = 0;
                while (isdigit(formula[i])) {
                    count = count * 10 + (formula[i] - '0');
                    i++;
                }
                if (count == 0) count = 1;
                int sum = 0;
                while (!weights.empty() && weights.top() != 0) {
                    sum += weights.top() * counts.top();
                    weights.pop();
                    counts.pop();
                }
                weights.pop(); // Pop the 0
                counts.pop(); // Pop the 0
                weights.push(sum);
                counts.push(count);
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
    
    // Reading the molecular formulas
    while (getline(cin, line)) {
        if (line == "0") break;
        cout << calculateWeight(line) << endl;
    }
    
    return 0;
}
