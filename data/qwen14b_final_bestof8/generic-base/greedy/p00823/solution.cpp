#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>

using namespace std;

int main() {
    unordered_map<string, int> atomic_weights;
    string line;
    
    // Read the atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        int pos = line.find(' ');
        string symbol = line.substr(0, pos);
        int weight = stoi(line.substr(pos + 1));
        atomic_weights[symbol] = weight;
    }
    
    // Process each molecular formula
    while (getline(cin, line)) {
        if (line == "0") break;
        
        long long weight = 0;
        bool unknown = false;
        int i = 0;
        int n = line.size();
        
        while (i < n) {
            if (isupper(line[i])) {
                string symbol;
                symbol += line[i++];
                if (i < n && islower(line[i])) symbol += line[i++];
                
                auto it = atomic_weights.find(symbol);
                if (it == atomic_weights.end()) {
                    unknown = true;
                    break;
                }
                
                int count = 1;
                if (i < n && isdigit(line[i])) {
                    count = 0;
                    while (i < n && isdigit(line[i])) {
                        count = count * 10 + (line[i++] - '0');
                    }
                }
                
                weight += (long long)it->second * count;
            } else if (line[i] == '(') {
                int balance = 1;
                int start = ++i;
                while (i < n && balance != 0) {
                    if (line[i] == '(') balance++;
                    else if (line[i] == ')') balance--;
                    i++;
                }
                string sub_formula = line.substr(start, i - start - 1);
                
                int count = 0;
                while (i < n && isdigit(line[i])) {
                    count = count * 10 + (line[i++] - '0');
                }
                
                if (count == 0) count = 1;
                
                long long sub_weight = 0;
                int j = 0;
                int m = sub_formula.size();
                while (j < m) {
                    if (isupper(sub_formula[j])) {
                        string symbol;
                        symbol += sub_formula[j++];
                        if (j < m && islower(sub_formula[j])) symbol += sub_formula[j++];
                        
                        auto it = atomic_weights.find(symbol);
                        if (it == atomic_weights.end()) {
                            unknown = true;
                            break;
                        }
                        
                        int sub_count = 1;
                        if (j < m && isdigit(sub_formula[j])) {
                            sub_count = 0;
                            while (j < m && isdigit(sub_formula[j])) {
                                sub_count = sub_count * 10 + (sub_formula[j++] - '0');
                            }
                        }
                        
                        sub_weight += (long long)it->second * sub_count;
                    }
                }
                
                if (unknown) break;
                
                weight += sub_weight * count;
            }
        }
        
        if (unknown) cout << "UNKNOWN\n";
        else cout << weight << "\n";
    }
    
    return 0;
}
