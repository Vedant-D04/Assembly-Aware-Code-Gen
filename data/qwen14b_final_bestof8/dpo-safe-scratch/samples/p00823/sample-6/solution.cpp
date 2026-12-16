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
        int pos = line.find(' ');
        string symbol = line.substr(0, pos);
        int weight = stoi(line.substr(pos + 1));
        atomic_weights[symbol] = weight;
    }

    // Read and process each molecular formula
    while (getline(cin, line)) {
        if (line == "0") break;
        int i = 0;
        long long weight = 0;
        bool valid = true;

        while (i < line.length()) {
            if (isupper(line[i])) {
                string symbol;
                symbol += line[i];
                if (i + 1 < line.length() && islower(line[i + 1])) {
                    symbol += line[i + 1];
                    i++;
                }
                auto it = atomic_weights.find(symbol);
                if (it != atomic_weights.end()) {
                    weight += it->second;
                } else {
                    valid = false;
                    break;
                }
            } else if (line[i] == '(') {
                int count = 1;
                int j = i + 1;
                while (j < line.length()) {
                    if (line[j] == '(') count++;
                    else if (line[j] == ')') count--;
                    if (count == 0) break;
                    j++;
                }
                if (count != 0) {
                    valid = false;
                    break;
                }
                string sub_formula = line.substr(i + 1, j - i - 1);
                long long sub_weight = 0;
                int k = 0;
                while (k < sub_formula.length()) {
                    if (isupper(sub_formula[k])) {
                        string symbol;
                        symbol += sub_formula[k];
                        if (k + 1 < sub_formula.length() && islower(sub_formula[k + 1])) {
                            symbol += sub_formula[k + 1];
                            k++;
                        }
                        auto it = atomic_weights.find(symbol);
                        if (it != atomic_weights.end()) {
                            sub_weight += it->second;
                        } else {
                            valid = false;
                            break;
                        }
                    } else if (line[k] == '(') {
                        int count = 1;
                        int m = k + 1;
                        while (m < sub_formula.length()) {
                            if (sub_formula[m] == '(') count++;
                            else if (sub_formula[m] == ')') count--;
                            if (count == 0) break;
                            m++;
                        }
                        if (count != 0) {
                            valid = false;
                            break;
                        }
                        string sub_sub_formula = sub_formula.substr(k + 1, m - k - 1);
                        long long sub_sub_weight = 0;
                        int n = 0;
                        while (n < sub_sub_formula.length()) {
                            if (isupper(sub_sub_formula[n])) {
                                string symbol;
                                symbol += sub_sub_formula[n];
                                if (n + 1 < sub_sub_formula.length() && islower(sub_sub_formula[n + 1])) {
                                    symbol += sub_sub_formula[n + 1];
                                    n++;
                                }
                                auto it = atomic_weights.find(symbol);
                                if (it != atomic_weights.end()) {
                                    sub_sub_weight += it->second;
                                } else {
                                    valid = false;
                                    break;
                                }
                            } else if (isdigit(sub_sub_formula[n])) {
                                int num = 0;
                                while (n < sub_sub_formula.length() && isdigit(sub_sub_formula[n])) {
                                    num = num * 10 + (sub_sub_formula[n] - '0');
                                    n++;
                                }
                                sub_sub_weight *= num;
                            }
                            n++;
                        }
                        if (!valid) break;
                        sub_weight += sub_sub_weight;
                    } else if (isdigit(sub_formula[k])) {
                        int num = 0;
                        while (k < sub_formula.length() && isdigit(sub_formula[k])) {
                            num = num * 10 + (sub_formula[k] - '0');
                            k++;
                        }
                        sub_weight *= num;
                    }
                    k++;
                }
                if (!valid) break;
                weight += sub_weight;
                i = j;
            } else if (isdigit(line[i])) {
                int num = 0;
                while (i < line.length() && isdigit(line[i])) {
                    num = num * 10 + (line[i] - '0');
                    i++;
                }
                weight *= num;
            }
            i++;
        }

        if (valid) cout << weight << endl;
        else cout << "UNKNOWN" << endl;
    }

    return 0;
}
