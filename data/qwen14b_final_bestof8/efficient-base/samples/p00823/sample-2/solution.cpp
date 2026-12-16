#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, int> atomic_weights;
    string line;
    while (getline(cin, line) && line != "END_OF_FIRST_PART") {
        int pos = line.find(' ');
        atomic_weights[line.substr(0, pos)] = stoi(line.substr(pos + 1));
    }

    vector<int> weights;
    while (getline(cin, line) && line != "0") {
        int weight = 0;
        bool valid = true;
        for (int i = 0; i < line.size(); ++i) {
            if (isupper(line[i])) {
                string symbol = {line[i]};
                if (i + 1 < line.size() && islower(line[i + 1])) {
                    symbol += line[i + 1];
                    ++i;
                }
                if (atomic_weights.find(symbol) == atomic_weights.end()) {
                    valid = false;
                    break;
                }
                weight += atomic_weights[symbol];

                if (i + 1 < line.size() && isdigit(line[i + 1])) {
                    int mul = line[i + 1] - '0';
                    if (i + 2 < line.size() && isdigit(line[i + 2])) {
                        mul = 10 * mul + (line[i + 2] - '0');
                        ++i;
                    }
                    weight *= mul;
                }
            } else if (line[i] == '(') {
                int depth = 1;
                int j = i + 1;
                for (; j < line.size() && depth > 0; ++j) {
                    if (line[j] == '(') ++depth;
                    else if (line[j] == ')') --depth;
                }
                int sub_weight = 0;
                bool sub_valid = true;
                for (int k = i + 1; k < j - 1; ++k) {
                    string sub_symbol = {line[k]};
                    if (k + 1 < j - 1 && islower(line[k + 1])) {
                        sub_symbol += line[k + 1];
                        ++k;
                    }
                    if (atomic_weights.find(sub_symbol) == atomic_weights.end()) {
                        sub_valid = false;
                        break;
                    }
                    sub_weight += atomic_weights[sub_symbol];

                    if (k + 1 < j - 1 && isdigit(line[k + 1])) {
                        int mul = line[k + 1] - '0';
                        if (k + 2 < j - 1 && isdigit(line[k + 2])) {
                            mul = 10 * mul + (line[k + 2] - '0');
                            ++k;
                        }
                        sub_weight *= mul;
                    }
                }
                if (!sub_valid) {
                    valid = false;
                    break;
                }
                weight += sub_weight;

                if (j < line.size() && isdigit(line[j])) {
                    int mul = line[j] - '0';
                    if (j + 1 < line.size() && isdigit(line[j + 1])) {
                        mul = 10 * mul + (line[j + 1] - '0');
                        ++j;
                    }
                    weight *= mul;
                }
                i = j - 1;
            }
        }
        if (valid) {
            weights.push_back(weight);
        } else {
            weights.push_back(-1);
        }
    }

    for (int w : weights) {
        if (w == -1) {
            cout << "UNKNOWN\n";
        } else {
            cout << w << "\n";
        }
    }

    return 0;
}
