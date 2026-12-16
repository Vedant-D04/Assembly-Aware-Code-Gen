#include <iostream>
#include <unordered_map>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, int> atomicWeights;
    string line;

    // Read the atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        size_t pos = line.find(' ');
        string symbol = line.substr(0, pos);
        int weight = stoi(line.substr(pos + 1));
        atomicWeights[symbol] = weight;
    }

    // Read and process molecular formulas
    while (getline(cin, line)) {
        if (line == "0") break;
        int weight = 0;
        size_t i = 0;
        bool valid = true;

        while (i < line.size()) {
            if (isupper(line[i])) {
                string symbol(1, line[i++]);
                if (i < line.size() && islower(line[i])) {
                    symbol += line[i++];
                }
                auto it = atomicWeights.find(symbol);
                if (it != atomicWeights.end()) {
                    weight += it->second;
                } else {
                    valid = false;
                    break;
                }
                if (i < line.size() && line[i] == '(') {
                    int count = 0;
                    size_t j = i;
                    while (j < line.size()) {
                        if (line[j] == '(') count++;
                        else if (line[j] == ')') count--;
                        if (count == 0) break;
                        j++;
                    }
                    if (count == 0) {
                        string subFormula = line.substr(i + 1, j - i - 1);
                        int repeat = 0;
                        while (j + 1 < line.size() && isdigit(line[j + 1])) {
                            repeat = repeat * 10 + (line[++j] - '0');
                        }
                        if (repeat >= 2 && repeat <= 99) {
                            weight += repeat * stoi(to_string(weight) + subFormula);
                            i = j + 1;
                            continue;
                        }
                    }
                }
            } else {
                valid = false;
                break;
            }
        }

        if (valid) cout << weight << '\n';
        else cout << "UNKNOWN" << '\n';
    }

    return 0;
}
