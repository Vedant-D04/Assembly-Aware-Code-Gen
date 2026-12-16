#include <iostream>
#include <unordered_map>
#include <string>

using namespace std;

// Function to parse and calculate the molecular weight
int parseFormula(const string& formula, const unordered_map<string, int>& atomicWeights) {
    int i = 0;
    int n = formula.size();
    int weight = 0;

    while (i < n) {
        if (formula[i] == '(') {
            // Find the matching closing parenthesis
            int balance = 1;
            int j = i + 1;
            while (j < n && balance != 0) {
                if (formula[j] == '(') balance++;
                else if (formula[j] == ')') balance--;
                j++;
            }
            // Parse the sub-formula inside the parentheses
            int subWeight = parseFormula(formula.substr(i + 1, j - i - 2), atomicWeights);
            // Parse the multiplier after the closing parenthesis
            int multiplier = 1;
            if (j < n && isdigit(formula[j])) {
                int k = j;
                while (k < n && isdigit(formula[k])) k++;
                multiplier = stoi(formula.substr(j, k - j));
                j = k;
            }
            weight += subWeight * multiplier;
            i = j;
        } else {
            // Parse an atomic symbol
            int j = i + 1;
            while (j < n && islower(formula[j])) j++;
            string symbol = formula.substr(i, j - i);
            auto it = atomicWeights.find(symbol);
            if (it == atomicWeights.end()) return -1; // Unknown atomic symbol
            weight += it->second;
            // Parse the multiplier after the atomic symbol
            if (j < n && isdigit(formula[j])) {
                int k = j;
                while (k < n && isdigit(formula[k])) k++;
                int multiplier = stoi(formula.substr(j, k - j));
                weight += (multiplier - 1) * it->second;
                j = k;
            }
            i = j;
        }
    }
    return weight;
}

int main() {
    unordered_map<string, int> atomicWeights;
    string line;
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        int spacePos = line.find(' ');
        string symbol = line.substr(0, spacePos);
        int weight = stoi(line.substr(spacePos + 1));
        atomicWeights[symbol] = weight;
    }

    while (getline(cin, line)) {
        if (line == "0") break;
        int weight = parseFormula(line, atomicWeights);
        if (weight == -1) cout << "UNKNOWN" << endl;
        else cout << weight << endl;
    }

    return 0;
}
