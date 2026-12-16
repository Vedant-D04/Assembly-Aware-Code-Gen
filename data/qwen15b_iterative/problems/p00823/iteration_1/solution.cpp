#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

// Function to calculate the molecular weight of a given molecular formula
int calculateMolecularWeight(const string& formula) {
    map<char, int> atomicWeights;
    // Populate atomic weights from the input
    while (!cin.eof()) {
        string symbol;
        cin >> symbol;
        if (symbol == "END_OF_FIRST_PART") break;
        int weight;
        cin >> weight;
        atomicWeights[symbol[0]] = weight;
    }

    int weight = 0;
    // Process the molecular formula
    for (char c : formula) {
        if (c >= 'A' && c <= 'Z') {
            weight += atomicWeights[c];
        } else if (c >= 'a' && c <= 'z') {
            weight += atomicWeights[c];
        } else if (c == '(') {
            int count = 0;
            char nextChar;
            cin >> nextChar;
            while (nextChar != ')') {
                count *= 10;
                count += nextChar - '0';
                cin >> nextChar;
            }
            weight += count * calculateMolecularWeight(formula.substr(1));
        }
    }
    return weight;
}

int main() {
    // Read atomic weights from the input
    map<char, int> atomicWeights;
    while (!cin.eof()) {
        string symbol;
        cin >> symbol;
        if (symbol == "END_OF_FIRST_PART") break;
        int weight;
        cin >> weight;
        atomicWeights[symbol[0]] = weight;
    }

    // Read molecular formulas from the input
    string formula;
    while (cin >> formula && formula != "0") {
        cout << calculateMolecularWeight(formula) << endl;
    }

    return 0;
}
