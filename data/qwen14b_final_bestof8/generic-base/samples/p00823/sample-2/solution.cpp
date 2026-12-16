#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>

using namespace std;

int main() {
    unordered_map<string, int> weights;
    string line;
    
    // Read atomic weights
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        int i = 0;
        while (isalpha(line[i])) ++i;
        string symbol = line.substr(0, i);
        int weight = stoi(line.substr(i));
        weights[symbol] = weight;
    }
    
    // Process molecular formulas
    while (getline(cin, line) && line != "0") {
        long long weight = 0;
        bool unknown = false;
        
        for (int i = 0; i < line.size(); ) {
            if (isalpha(line[i])) {
                int j = i + 1;
                while (j < line.size() && islower(line[j])) ++j;
                string atom = line.substr(i, j - i);
                if (weights.find(atom) == weights.end()) {
                    unknown = true;
                    break;
                }
                int count = 1;
                if (j < line.size() && isdigit(line[j])) {
                    int k = j;
                    while (k < line.size() && isdigit(line[k])) ++k;
                    count = stoi(line.substr(j, k - j));
                    j = k;
                }
                weight += (long long)weights[atom] * count;
                i = j;
            } else if (line[i] == '(') {
                int balance = 1;
                int j = i + 1;
                while (j < line.size() && balance != 0) {
                    if (line[j] == '(') ++balance;
                    else if (line[j] == ')') --balance;
                    ++j;
                }
                string subformula = line.substr(i + 1, j - i - 2);
                int count = 1;
                if (j < line.size() && isdigit(line[j])) {
                    int k = j;
                    while (k < line.size() && isdigit(line[k])) ++k;
                    count = stoi(line.substr(j, k - j));
                    j = k;
                }
                weight += (long long)count * calculateWeight(subformula, weights, unknown);
                if (unknown) break;
                i = j;
            } else {
                ++i;
            }
        }
        
        if (unknown) cout << "UNKNOWN\n";
        else cout << weight << "\n";
    }
    
    return 0;
}

long long calculateWeight(const string& formula, const unordered_map<string, int>& weights, bool& unknown) {
    long long weight = 0;
    for (int i = 0; i < formula.size(); ) {
        if (isalpha(formula[i])) {
            int j = i + 1;
            while (j < formula.size() && islower(formula[j])) ++j;
            string atom = formula.substr(i, j - i);
            if (weights.find(atom) == weights.end()) {
                unknown = true;
                return 0;
            }
            int count = 1;
            if (j < formula.size() && isdigit(formula[j])) {
                int k = j;
                while (k < formula.size() && isdigit(formula[k])) ++k;
                count = stoi(formula.substr(j, k - j));
                j = k;
            }
            weight += (long long)weights[atom] * count;
            i = j;
        } else if (formula[i] == '(') {
            int balance = 1;
            int j = i + 1;
            while (j < formula.size() && balance != 0) {
                if (formula[j] == '(') ++balance;
                else if (formula[j] == ')') --balance;
                ++j;
            }
            string subformula = formula.substr(i + 1, j - i - 2);
            int count = 1;
            if (j < formula.size() && isdigit(formula[j])) {
                int k = j;
                while (k < formula.size() && isdigit(formula[k])) ++k;
                count = stoi(formula.substr(j, k - j));
                j = k;
            }
            weight += (long long)count * calculateWeight(subformula, weights, unknown);
            if (unknown) return 0;
            i = j;
        } else {
            ++i;
        }
    }
    return weight;
}
