#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, int> atomicWeights;
    string line;
    
    // Read the atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        
        int i = 0;
        while (i < line.size() && !isspace(line[i])) ++i;
        string symbol = line.substr(0, i);
        
        while (i < line.size() && isspace(line[i])) ++i;
        int weight = stoi(line.substr(i));
        
        atomicWeights[symbol] = weight;
    }
    
    // Process molecular formulas
    while (getline(cin, line)) {
        if (line == "0") break;
        
        long long weight = 0;
        bool unknown = false;
        int n = line.size();
        
        for (int i = 0; i < n;) {
            if (isupper(line[i])) {
                string symbol;
                symbol += line[i++];
                
                if (i < n && islower(line[i])) symbol += line[i++];
                
                auto it = atomicWeights.find(symbol);
                if (it == atomicWeights.end()) {
                    unknown = true;
                    break;
                } else {
                    weight += it->second;
                }
                
                if (i < n && line[i] == '(') {
                    int openCount = 1;
                    int start = i + 1;
                    
                    while (i < n && openCount > 0) {
                        if (line[i] == '(') ++openCount;
                        else if (line[i] == ')') --openCount;
                        ++i;
                    }
                    
                    string subFormula = line.substr(start, i - start - 1);
                    
                    int repeat = 0;
                    while (i < n && isdigit(line[i])) {
                        repeat = repeat * 10 + (line[i] - '0');
                        ++i;
                    }
                    
                    if (repeat == 0) repeat = 1;
                    
                    long long subWeight = 0;
                    int j = 0;
                    while (j < subFormula.size()) {
                        if (isupper(subFormula[j])) {
                            string subSymbol;
                            subSymbol += subFormula[j++];
                            
                            if (j < subFormula.size() && islower(subFormula[j])) subSymbol += subFormula[j++];
                            
                            auto subIt = atomicWeights.find(subSymbol);
                            if (subIt == atomicWeights.end()) {
                                unknown = true;
                                break;
                            } else {
                                subWeight += subIt->second;
                            }
                        }
                    }
                    
                    if (unknown) break;
                    
                    weight += subWeight * repeat;
                }
            } else if (isdigit(line[i])) {
                int repeat = 0;
                while (i < n && isdigit(line[i])) {
                    repeat = repeat * 10 + (line[i] - '0');
                    ++i;
                }
                
                weight *= repeat;
            } else {
                ++i;
            }
        }
        
        if (unknown) cout << "UNKNOWN\n";
        else cout << weight << "\n";
    }
    
    return 0;
}
