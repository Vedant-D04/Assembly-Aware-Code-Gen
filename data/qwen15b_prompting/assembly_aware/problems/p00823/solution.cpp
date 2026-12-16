#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

// Function to parse the atomic table
void parseAtomicTable(const vector<string>& atomicTable) {
    map<char, int> atomicWeights;
    for (const auto& line : atomicTable) {
        size_t pos = line.find(' ');
        char symbol = line[0];
        int weight = stoi(line.substr(pos + 1));
        atomicWeights[symbol] = weight;
    }
}

// Function to calculate the molecular weight of a molecular formula
int calculateMolecularWeight(const string& formula, const map<char, int>& atomicWeights) {
    int weight = 0;
    int currentWeight = 1;
    int multiplier = 1;

    for (char c : formula) {
        if (isdigit(c)) {
            multiplier *= (c - '0');
        } else if (c == '(') {
            int balance = 1;
            int start = formula.find_first_of('(', currentWeight);
            while (balance > 0 && start != string::npos) {
                if (formula[start] == '(') balance++;
                else balance--;
                start++;
            }
            string subFormula = formula.substr(currentWeight, start - currentWeight);
            currentWeight += subFormula.size();
            weight += calculateMolecularWeight(subFormula, atomicWeights) * multiplier;
            multiplier = 1;
        } else {
            if (multiplier > 1) {
                weight += atomicWeights[c] * multiplier;
                multiplier = 1;
            } else {
                weight += atomicWeights[c];
            }
        }
    }

    return weight;
}

int main() {
    vector<string> atomicTable;
    string line;
    while (getline(cin, line) && line != "END_OF_FIRST_PART") {
        atomicTable.push_back(line);
    }

    parseAtomicTable(atomicTable);

    while (cin >> line) {
        cout << calculateMolecularWeight(line, atomicWeights) << endl;
    }

    return 0;
}
