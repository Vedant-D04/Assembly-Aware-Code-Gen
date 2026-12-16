#include <iostream>
#include <string>
#include <unordered_map>
#include <stack>
#include <cctype>

using namespace std;

unordered_map<string, int> atomicWeights;

int parseNumber(const string& str, int& pos) {
    int num = 0;
    while (pos < str.size() && isdigit(str[pos])) {
        num = num * 10 + (str[pos] - '0');
        ++pos;
    }
    return num;
}

int calculateWeight(const string& formula) {
    stack<int> weights;
    int pos = 0;
    int n = formula.size();
    
    while (pos < n) {
        if (isalpha(formula[pos])) {
            string symbol(1, formula[pos]);
            ++pos;
            if (pos < n && islower(formula[pos])) {
                symbol += formula[pos];
                ++pos;
            }
            if (atomicWeights.find(symbol) == atomicWeights.end()) {
                return -1; // Unknown atomic symbol
            }
            weights.push(atomicWeights[symbol]);
        } else if (formula[pos] == '(') {
            ++pos;
            int subWeight = calculateWeight(formula);
            if (subWeight == -1) {
                return -1; // Unknown atomic symbol in sub-formula
            }
            weights.push(subWeight);
        } else if (formula[pos] == ')') {
            ++pos;
            int count = parseNumber(formula, pos);
            int subWeight = 0;
            for (int i = 0; i < count; ++i) {
                subWeight += weights.top();
                weights.pop();
            }
            weights.push(subWeight);
        }
    }
    
    int totalWeight = 0;
    while (!weights.empty()) {
        totalWeight += weights.top();
        weights.pop();
    }
    return totalWeight;
}

int main() {
    string line;
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") {
            break;
        }
        int spacePos = line.find(' ');
        string symbol = line.substr(0, spacePos);
        int weight = stoi(line.substr(spacePos + 1));
        atomicWeights[symbol] = weight;
    }
    
    while (getline(cin, line)) {
        if (line == "0") {
            break;
        }
        int weight = calculateWeight(line);
        if (weight == -1) {
            cout << "UNKNOWN" << endl;
        } else {
            cout << weight << endl;
        }
    }
    
    return 0;
}
