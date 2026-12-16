#include <iostream>
#include <unordered_map>
#include <string>
#include <stack>

using namespace std;

int parseNumber(const string& formula, int& pos) {
    int num = 0;
    while (pos < formula.size() && isdigit(formula[pos])) {
        num = num * 10 + (formula[pos] - '0');
        ++pos;
    }
    return max(num, 1);
}

int calculateWeight(const string& formula, const unordered_map<string, int>& atomicWeights) {
    stack<int> counts;
    int currentCount = 1;
    int totalWeight = 0;
    int pos = 0;

    while (pos < formula.size()) {
        if (isalpha(formula[pos])) {
            string symbol;
            if (isupper(formula[pos])) {
                symbol += formula[pos++];
                if (pos < formula.size() && islower(formula[pos])) {
                    symbol += formula[pos++];
                }
            }

            auto it = atomicWeights.find(symbol);
            if (it == atomicWeights.end()) {
                return -1; // UNKNOWN
            }

            totalWeight += it->second * currentCount;
        } else if (formula[pos] == '(') {
            counts.push(currentCount);
            currentCount *= parseNumber(formula, ++pos);
        } else if (formula[pos] == ')') {
            currentCount /= counts.top();
            counts.pop();
            ++pos;
        }
    }

    return totalWeight;
}

int main() {
    unordered_map<string, int> atomicWeights;
    string line;

    while (getline(cin, line) && line != "END_OF_FIRST_PART") {
        int spacePos = line.find(' ');
        string symbol = line.substr(0, spacePos);
        int weight = stoi(line.substr(spacePos + 1));
        atomicWeights[symbol] = weight;
    }

    while (getline(cin, line) && !line.empty()) {
        int weight = calculateWeight(line, atomicWeights);
        if (weight == -1) {
            cout << "UNKNOWN" << endl;
        } else {
            cout << weight << endl;
        }
    }

    return 0;
}
