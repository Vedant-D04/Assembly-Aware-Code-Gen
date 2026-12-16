#include <iostream>
#include <unordered_map>
#include <stack>
#include <string>
#include <cctype>

using namespace std;

int main() {
    unordered_map<string, int> atomicWeights;
    string line;

    // Read the atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        int spacePos = line.find(' ');
        string symbol = line.substr(0, spacePos);
        int weight = stoi(line.substr(spacePos + 1));
        atomicWeights[symbol] = weight;
    }

    // Function to parse and calculate the molecular weight
    auto calculateWeight = [&atomicWeights](const string& formula) -> string {
        stack<int> weights;
        stack<int> counts;
        string currentSymbol;
        int currentCount = 0;

        for (char ch : formula) {
            if (isupper(ch)) {
                if (!currentSymbol.empty()) {
                    if (currentCount == 0) currentCount = 1;
                    weights.push(atomicWeights.count(currentSymbol) ? atomicWeights[currentSymbol] * currentCount : -1);
                    counts.push(currentCount);
                    currentSymbol.clear();
                    currentCount = 0;
                }
                currentSymbol += ch;
            } else if (islower(ch)) {
                currentSymbol += ch;
            } else if (isdigit(ch)) {
                currentCount = currentCount * 10 + (ch - '0');
            } else if (ch == '(') {
                if (!currentSymbol.empty()) {
                    if (currentCount == 0) currentCount = 1;
                    weights.push(atomicWeights.count(currentSymbol) ? atomicWeights[currentSymbol] * currentCount : -1);
                    counts.push(currentCount);
                    currentSymbol.clear();
                    currentCount = 0;
                }
                weights.push(-1); // Marker for '('
                counts.push(0);
            } else if (ch == ')') {
                if (!currentSymbol.empty()) {
                    if (currentCount == 0) currentCount = 1;
                    weights.push(atomicWeights.count(currentSymbol) ? atomicWeights[currentSymbol] * currentCount : -1);
                    counts.push(currentCount);
                    currentSymbol.clear();
                    currentCount = 0;
                }
                int sum = 0;
                while (!weights.empty() && weights.top() != -1) {
                    sum += weights.top() * counts.top();
                    weights.pop();
                    counts.pop();
                }
                weights.pop(); // Remove the marker for '('
                int repeatCount = counts.top();
                counts.pop();
                weights.push(sum * repeatCount);
                counts.push(repeatCount);
            }
        }

        if (!currentSymbol.empty()) {
            if (currentCount == 0) currentCount = 1;
            weights.push(atomicWeights.count(currentSymbol) ? atomicWeights[currentSymbol] * currentCount : -1);
            counts.push(currentCount);
        }

        int totalWeight = 0;
        bool unknown = false;
        while (!weights.empty()) {
            if (weights.top() == -1) {
                unknown = true;
            } else {
                totalWeight += weights.top();
            }
            weights.pop();
        }

        return unknown ? "UNKNOWN" : to_string(totalWeight);
    };

    // Read and process each molecular formula
    while (getline(cin, line)) {
        if (line == "0") break;
        cout << calculateWeight(line) << endl;
    }

    return 0;
}
