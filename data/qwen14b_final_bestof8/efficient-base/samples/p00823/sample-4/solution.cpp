#include <iostream>
#include <unordered_map>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, int> atomicWeights;
    string line;
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        int spacePos = line.find(' ');
        atomicWeights[line.substr(0, spacePos)] = stoi(line.substr(spacePos + 1));
    }

    while (getline(cin, line)) {
        if (line == "0") break;
        int i = 0;
        long long weight = 0;
        bool valid = true;
        while (i < line.size()) {
            if (isupper(line[i])) {
                int len = 1;
                if (i + 1 < line.size() && islower(line[i + 1])) {
                    len++;
                }
                string atom = line.substr(i, len);
                auto it = atomicWeights.find(atom);
                if (it != atomicWeights.end()) {
                    weight += it->second;
                } else {
                    valid = false;
                    break;
                }
                i += len;
            } else if (line[i] == '(') {
                int balance = 1;
                int start = i + 1;
                while (balance != 0) {
                    i++;
                    if (line[i] == '(') balance++;
                    else if (line[i] == ')') balance--;
                }
                string subFormula = line.substr(start, i - start);
                int repeat = 0;
                while (i + 1 < line.size() && isdigit(line[i + 1])) {
                    repeat = repeat * 10 + (line[i + 1] - '0');
                    i++;
                }
                if (repeat == 0) repeat = 1;
                long long subWeight = 0;
                int j = 0;
                while (j < subFormula.size()) {
                    if (isupper(subFormula[j])) {
                        int len = 1;
                        if (j + 1 < subFormula.size() && islower(subFormula[j + 1])) {
                            len++;
                        }
                        string atom = subFormula.substr(j, len);
                        auto it = atomicWeights.find(atom);
                        if (it != atomicWeights.end()) {
                            subWeight += it->second;
                        } else {
                            valid = false;
                            break;
                        }
                        j += len;
                    } else if (subFormula[j] == '(') {
                        int balance = 1;
                        int start = j + 1;
                        while (balance != 0) {
                            j++;
                            if (subFormula[j] == '(') balance++;
                            else if (subFormula[j] == ')') balance--;
                        }
                        string subSubFormula = subFormula.substr(start, j - start);
                        int subRepeat = 0;
                        while (j + 1 < subFormula.size() && isdigit(subFormula[j + 1])) {
                            subRepeat = subRepeat * 10 + (subFormula[j + 1] - '0');
                            j++;
                        }
                        if (subRepeat == 0) subRepeat = 1;
                        subWeight += parseFormula(subSubFormula, atomicWeights) * subRepeat;
                    }
                }
                weight += subWeight * repeat;
                i++;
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
