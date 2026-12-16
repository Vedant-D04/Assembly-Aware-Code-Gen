#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <cctype>

using namespace std;

int parseNumber(const string& formula, int& index) {
    int number = 0;
    while (index < formula.size() && isdigit(formula[index])) {
        number = number * 10 + (formula[index] - '0');
        index++;
    }
    return number > 0 ? number : 1;
}

int calculateWeight(const string& formula, const unordered_map<string, int>& weights) {
    int weight = 0;
    int i = 0;
    while (i < formula.size()) {
        if (isalpha(formula[i])) {
            string symbol;
            if (isupper(formula[i])) {
                symbol += formula[i];
                i++;
                if (i < formula.size() && islower(formula[i])) {
                    symbol += formula[i];
                    i++;
                }
            }
            auto it = weights.find(symbol);
            if (it == weights.end()) {
                return -1; // Unknown symbol
            }
            weight += it->second * parseNumber(formula, i);
        } else if (formula[i] == '(') {
            int openCount = 1;
            int start = ++i;
            while (openCount != 0) {
                if (formula[i] == '(') {
                    openCount++;
                } else if (formula[i] == ')') {
                    openCount--;
                }
                i++;
            }
            int subWeight = calculateWeight(formula.substr(start, i - start - 1), weights);
            if (subWeight == -1) {
                return -1; // Unknown symbol in sub-formula
            }
            weight += subWeight * parseNumber(formula, i);
        }
    }
    return weight;
}

int main() {
    unordered_map<string, int> weights;
    string line;
    while (getline(cin, line) && line != "END_OF_FIRST_PART") {
        int spaceIndex = line.find(' ');
        string symbol = line.substr(0, spaceIndex);
        int weight = stoi(line.substr(spaceIndex + 1));
        weights[symbol] = weight;
    }

    vector<string> formulas;
    while (getline(cin, line) && line != "0") {
        formulas.push_back(line);
    }

    for (const string& formula : formulas) {
        int weight = calculateWeight(formula, weights);
        if (weight == -1) {
            cout << "UNKNOWN" << endl;
        } else {
            cout << weight << endl;
        }
    }

    return 0;
}
