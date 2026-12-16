#include <iostream>
#include <unordered_map>
#include <string>

using namespace std;

int main() {
    unordered_map<string, int> atomicWeights;
    string line;
    
    // Read atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        int spacePos = line.find(' ');
        string symbol = line.substr(0, spacePos);
        int weight = stoi(line.substr(spacePos + 1));
        atomicWeights[symbol] = weight;
    }
    
    // Process molecular formulas
    while (getline(cin, line)) {
        if (line == "0") break;
        
        long long totalWeight = 0;
        bool unknown = false;
        for (size_t i = 0; i < line.size(); ++i) {
            if (isalpha(line[i])) {
                size_t j = i + 1;
                while (j < line.size() && islower(line[j])) ++j;
                string symbol = line.substr(i, j - i);
                if (atomicWeights.count(symbol) == 0) {
                    unknown = true;
                    break;
                }
                int weight = atomicWeights[symbol];
                
                int repeat = 1;
                if (j < line.size() && line[j] == '(') {
                    int openCount = 1;
                    size_t k = j + 1;
                    while (k < line.size() && (openCount > 0 || !isdigit(line[k]))) {
                        if (line[k] == '(') ++openCount;
                        else if (line[k] == ')') --openCount;
                        ++k;
                    }
                    string subFormula = line.substr(j + 1, k - j - 2);
                    repeat = stoi(line.substr(k));
                    j = k;
                } else if (j < line.size() && isdigit(line[j])) {
                    repeat = stoi(line.substr(j));
                    while (j < line.size() && isdigit(line[j])) ++j;
                }
                
                totalWeight += (long long)weight * repeat;
                i = j - 1;
            }
        }
        
        if (unknown) cout << "UNKNOWN\n";
        else cout << totalWeight << "\n";
    }
    
    return 0;
}
