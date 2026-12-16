#include <iostream>
#include <unordered_map>
#include <string>

using namespace std;

int main() {
    unordered_map<string, int> atomic_weights;
    string line;
    
    // Read the atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        size_t space_pos = line.find(' ');
        string symbol = line.substr(0, space_pos);
        int weight = stoi(line.substr(space_pos + 1));
        atomic_weights[symbol] = weight;
    }
    
    // Process each molecular formula
    while (getline(cin, line)) {
        if (line == "0") break;
        
        long long weight = 0;
        bool valid = true;
        int i = 0;
        int n = line.size();
        
        while (i < n) {
            if (isupper(line[i])) {
                string symbol(1, line[i]);
                ++i;
                if (i < n && islower(line[i])) {
                    symbol += line[i];
                    ++i;
                }
                auto it = atomic_weights.find(symbol);
                if (it == atomic_weights.end()) {
                    valid = false;
                    break;
                }
                weight += it->second;
                
                if (i < n && line[i] >= '2' && line[i] <= '9') {
                    int repeat = 0;
                    while (i < n && line[i] >= '0' && line[i] <= '9') {
                        repeat = repeat * 10 + (line[i] - '0');
                        ++i;
                    }
                    weight *= repeat;
                }
            } else if (line[i] == '(') {
                int balance = 1;
                int start = i + 1;
                ++i;
                while (i < n && balance != 0) {
                    if (line[i] == '(') ++balance;
                    else if (line[i] == ')') --balance;
                    ++i;
                }
                if (i >= n || !isdigit(line[i])) {
                    valid = false;
                    break;
                }
                int repeat = 0;
                while (i < n && line[i] >= '0' && line[i] <= '9') {
                    repeat = repeat * 10 + (line[i] - '0');
                    ++i;
                }
                string subformula = line.substr(start, i - start - 1);
                long long subweight = 0;
                int j = 0;
                int sn = subformula.size();
                while (j < sn) {
                    if (isupper(subformula[j])) {
                        string subsymbol(1, subformula[j]);
                        ++j;
                        if (j < sn && islower(subformula[j])) {
                            subsymbol += subformula[j];
                            ++j;
                        }
                        auto it = atomic_weights.find(subsymbol);
                        if (it == atomic_weights.end()) {
                            valid = false;
                            break;
                        }
                        subweight += it->second;
                        
                        if (j < sn && subformula[j] >= '2' && subformula[j] <= '9') {
                            int subrepeat = 0;
                            while (j < sn && subformula[j] >= '0' && subformula[j] <= '9') {
                                subrepeat = subrepeat * 10 + (subformula[j] - '0');
                                ++j;
                            }
                            subweight *= subrepeat;
                        }
                    }
                }
                if (!valid) break;
                weight += subweight * repeat;
            } else {
                valid = false;
                break;
            }
        }
        
        if (valid) cout << weight << "\n";
        else cout << "UNKNOWN\n";
    }
    
    return 0;
}
