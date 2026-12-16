#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, int> atomic_weights;
    string line;
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        int i = 0;
        while (i < line.size() && !isspace(line[i])) ++i;
        string symbol = line.substr(0, i);
        int weight = stoi(line.substr(i));
        atomic_weights[symbol] = weight;
    }

    while (getline(cin, line)) {
        if (line == "0") break;
        long long total_weight = 0;
        int i = 0;
        while (i < line.size()) {
            if (isupper(line[i])) {
                string symbol;
                symbol += line[i++];
                if (i < line.size() && islower(line[i])) {
                    symbol += line[i++];
                }
                int count = 1;
                if (i < line.size() && isdigit(line[i])) {
                    int num = 0;
                    while (i < line.size() && isdigit(line[i])) {
                        num = num * 10 + (line[i++] - '0');
                    }
                    count = num;
                }
                if (atomic_weights.find(symbol) != atomic_weights.end()) {
                    total_weight += static_cast<long long>(atomic_weights[symbol]) * count;
                } else {
                    total_weight = -1; // Mark as unknown
                    break;
                }
            } else if (line[i] == '(') {
                int depth = 1;
                int start = i + 1;
                while (i < line.size()) {
                    if (line[i] == '(') ++depth;
                    else if (line[i] == ')') --depth;
                    if (depth == 0) break;
                    ++i;
                }
                string sub_formula = line.substr(start, i - start);
                long long sub_weight = 0;
                if (sub_formula.size() > 0) {
                    int j = 0;
                    while (j < sub_formula.size()) {
                        if (isupper(sub_formula[j])) {
                            string sub_symbol;
                            sub_symbol += sub_formula[j++];
                            if (j < sub_formula.size() && islower(sub_formula[j])) {
                                sub_symbol += sub_formula[j++];
                            }
                            int sub_count = 1;
                            if (j < sub_formula.size() && isdigit(sub_formula[j])) {
                                int num = 0;
                                while (j < sub_formula.size() && isdigit(sub_formula[j])) {
                                    num = num * 10 + (sub_formula[j++] - '0');
                                }
                                sub_count = num;
                            }
                            if (atomic_weights.find(sub_symbol) != atomic_weights.end()) {
                                sub_weight += static_cast<long long>(atomic_weights[sub_symbol]) * sub_count;
                            } else {
                                sub_weight = -1; // Mark as unknown
                                break;
                            }
                        }
                    }
                }
                if (sub_weight == -1) {
                    total_weight = -1; // Mark as unknown
                    break;
                }
                i++;
                if (i < line.size() && isdigit(line[i])) {
                    int num = 0;
                    while (i < line.size() && isdigit(line[i])) {
                        num = num * 10 + (line[i++] - '0');
                    }
                    total_weight += sub_weight * num;
                } else {
                    total_weight += sub_weight;
                }
            }
        }
        if (total_weight == -1) {
            cout << "UNKNOWN\n";
        } else {
            cout << total_weight << '\n';
        }
    }
    return 0;
}
