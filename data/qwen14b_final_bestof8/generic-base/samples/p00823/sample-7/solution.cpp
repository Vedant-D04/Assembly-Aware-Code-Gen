#include <iostream>
#include <string>
#include <unordered_map>
#include <cctype>

using namespace std;

int main() {
    unordered_map<string, int> atomic_weights;
    string line;
    
    // Read atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        size_t space_pos = line.find(' ');
        string symbol = line.substr(0, space_pos);
        int weight = stoi(line.substr(space_pos + 1));
        atomic_weights[symbol] = weight;
    }
    
    // Read molecular formulas
    while (getline(cin, line)) {
        if (line == "0") break;
        
        long long total_weight = 0;
        size_t i = 0;
        while (i < line.size()) {
            if (isupper(line[i])) {
                string symbol;
                symbol += line[i++];
                if (i < line.size() && islower(line[i])) {
                    symbol += line[i++];
                }
                auto it = atomic_weights.find(symbol);
                if (it == atomic_weights.end()) {
                    cout << "UNKNOWN\n";
                    goto next_formula;
                }
                total_weight += it->second;
                
                if (i < line.size() && line[i] == '(') {
                    long long repeat = 1;
                    size_t start = ++i;
                    int open_parentheses = 1;
                    while (open_parentheses) {
                        if (line[i] == '(') open_parentheses++;
                        else if (line[i] == ')') open_parentheses--;
                        i++;
                    }
                    string sub_formula = line.substr(start, i - start - 1);
                    
                    if (i < line.size() && isdigit(line[i])) {
                        repeat = 0;
                        while (i < line.size() && isdigit(line[i])) {
                            repeat = repeat * 10 + line[i++] - '0';
                        }
                    }
                    
                    long long sub_weight = 0;
                    size_t j = 0;
                    while (j < sub_formula.size()) {
                        if (isupper(sub_formula[j])) {
                            string sub_symbol;
                            sub_symbol += sub_formula[j++];
                            if (j < sub_formula.size() && islower(sub_formula[j])) {
                                sub_symbol += sub_formula[j++];
                            }
                            auto sub_it = atomic_weights.find(sub_symbol);
                            if (sub_it == atomic_weights.end()) {
                                cout << "UNKNOWN\n";
                                goto next_formula;
                            }
                            sub_weight += sub_it->second;
                            
                            if (j < sub_formula.size() && sub_formula[j] == '(') {
                                long long sub_repeat = 1;
                                size_t sub_start = ++j;
                                int sub_open_parentheses = 1;
                                while (sub_open_parentheses) {
                                    if (sub_formula[j] == '(') sub_open_parentheses++;
                                    else if (sub_formula[j] == ')') sub_open_parentheses--;
                                    j++;
                                }
                                string sub_sub_formula = sub_formula.substr(sub_start, j - sub_start - 1);
                                
                                if (j < sub_formula.size() && isdigit(sub_formula[j])) {
                                    sub_repeat = 0;
                                    while (j < sub_formula.size() && isdigit(sub_formula[j])) {
                                        sub_repeat = sub_repeat * 10 + sub_formula[j++] - '0';
                                    }
                                }
                                
                                long long sub_sub_weight = 0;
                                size_t k = 0;
                                while (k < sub_sub_formula.size()) {
                                    if (isupper(sub_sub_formula[k])) {
                                        string sub_sub_symbol;
                                        sub_sub_symbol += sub_sub_formula[k++];
                                        if (k < sub_sub_formula.size() && islower(sub_sub_formula[k])) {
                                            sub_sub_symbol += sub_sub_formula[k++];
                                        }
                                        auto sub_sub_it = atomic_weights.find(sub_sub_symbol);
                                        if (sub_sub_it == atomic_weights.end()) {
                                            cout << "UNKNOWN\n";
                                            goto next_formula;
                                        }
                                        sub_sub_weight += sub_sub_it->second;
                                        
                                        if (k < sub_sub_formula.size() && sub_sub_formula[k] == '(') {
                                            long long sub_sub_repeat = 1;
                                            size_t sub_sub_start = ++k;
                                            int sub_sub_open_parentheses = 1;
                                            while (sub_sub_open_parentheses) {
                                                if (sub_sub_formula[k] == '(') sub_sub_open_parentheses++;
                                                else if (sub_sub_formula[k] == ')') sub_sub_open_parentheses--;
                                                k++;
                                            }
                                            string sub_sub_sub_formula = sub_sub_formula.substr(sub_sub_start, k - sub_sub_start - 1);
                                            
                                            if (k < sub_sub_formula.size() && isdigit(sub_sub_formula[k])) {
                                                sub_sub_repeat = 0;
                                                while (k < sub_sub_formula.size() && isdigit(sub_sub_formula[k])) {
                                                    sub_sub_repeat = sub_sub_repeat * 10 + sub_sub_formula[k++] - '0';
                                                }
                                            }
                                            
                                            sub_sub_weight += sub_sub_repeat * sub_sub_sub_formula.size();
                                        }
                                    }
                                }
                                
                                sub_weight += sub_repeat * sub_sub_weight;
                            }
                        }
                    }
                    
                    total_weight += repeat * sub_weight;
                }
            }
        }
        
        cout << total_weight << "\n";
        
        next_formula:;
    }
    
    return 0;
}
