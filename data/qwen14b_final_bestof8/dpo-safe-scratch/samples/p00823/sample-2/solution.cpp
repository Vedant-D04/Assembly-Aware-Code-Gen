#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>

using namespace std;

int parseNumber(const string& str, int& pos) {
    int num = 0;
    while (pos < str.size() && isdigit(str[pos])) {
        num = num * 10 + (str[pos] - '0');
        ++pos;
    }
    return num;
}

int calculateWeight(const string& formula, const unordered_map<string, int>& weights) {
    int weight = 0;
    int i = 0;
    while (i < formula.size()) {
        if (isalpha(formula[i])) {
            string symbol;
            symbol += formula[i];
            ++i;
            if (i < formula.size() && islower(formula[i])) {
                symbol += formula[i];
                ++i;
            }
            auto it = weights.find(symbol);
            if (it == weights.end()) {
                return -1; // Unknown symbol
            }
            int count = parseNumber(formula, i);
            if (count == 0) {
                count = 1;
            }
            weight += it->second * count;
        } else if (formula[i] == '(') {
            ++i;
            int nestedWeight = calculateWeight(formula, weights);
            if (nestedWeight == -1) {
                return -1; // Unknown symbol in nested formula
            }
            int count = parseNumber(formula, i);
            if (count == 0) {
                count = 1;
            }
            weight += nestedWeight * count;
        } else if (formula[i] == ')') {
            ++i;
            break;
        }
    }
    return weight;
}

int main() {
    unordered_map<string, int> weights;
    string line;
    while (getline(cin, line) && line != "END_OF_FIRST_PART") {
        int spacePos = line.find(' ');
        string symbol = line.substr(0, spacePos);
        int weight = stoi(line.substr(spacePos + 1));
        weights[symbol] = weight;
    }

    while (getline(cin, line) && line != "0") {
        int weight = calculateWeight(line, weights);
        if (weight == -1) {
            cout << "UNKNOWN" << endl;
        } else {
            cout << weight << endl;
        }
    }

    return 0;
}
