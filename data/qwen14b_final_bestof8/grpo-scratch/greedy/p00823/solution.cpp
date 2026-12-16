#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>

using namespace std;

int parseNumber(const string& formula, int& index) {
    int num = 0;
    while (index < formula.size() && isdigit(formula[index])) {
        num = num * 10 + (formula[index] - '0');
        ++index;
    }
    return num == 0 ? 1 : num;
}

int calculateWeight(const string& formula, const unordered_map<string, int>& atomicWeights, int& index) {
    int weight = 0;
    while (index < formula.size()) {
        if (isalpha(formula[index])) {
            string symbol;
            if (isupper(formula[index])) {
                symbol += formula[index++];
                if (index < formula.size() && islower(formula[index])) {
                    symbol += formula[index++];
                }
            }
            auto it = atomicWeights.find(symbol);
            if (it == atomicWeights.end()) {
                return -1; // Unknown atomic symbol
            }
            weight += it->second * parseNumber(formula, index);
        } else if (formula[index] == '(') {
            ++index;
            int subWeight = calculateWeight(formula, atomicWeights, index);
            if (subWeight == -1) {
                return -1; // Unknown atomic symbol in sub-formula
            }
            weight += subWeight * parseNumber(formula, index);
        } else if (formula[index] == ')') {
            ++index;
            return weight;
        } else {
            ++index; // Skip any other characters
        }
    }
    return weight;
}

int main() {
    unordered_map<string, int> atomicWeights;
    string line;
    
    // Read the atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") {
            break;
        }
        int spacePos = line.find(' ');
        string symbol = line.substr(0, spacePos);
        int weight = stoi(line.substr(spacePos + 1));
        atomicWeights[symbol] = weight;
    }
    
    // Read and process each molecular formula
    while (getline(cin, line)) {
        if (line == "0") {
            break;
        }
        int index = 0;
        int weight = calculateWeight(line, atomicWeights, index);
        if (weight == -1) {
            cout << "UNKNOWN" << endl;
        } else {
            cout << weight << endl;
        }
    }
    
    return 0;
}
