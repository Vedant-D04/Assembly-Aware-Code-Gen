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
    
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        int pos = line.find(' ');
        string symbol = line.substr(0, pos);
        int weight = stoi(line.substr(pos + 1));
        atomicWeights[symbol] = weight;
    }

    while (getline(cin, line)) {
        if (line == "0") break;
        
        long long totalWeight = 0;
        int n = line.size();
        for (int i = 0; i < n;) {
            if (isupper(line[i])) {
                string symbol(1, line[i++]);
                if (i < n && islower(line[i])) {
                    symbol += line[i++];
                }
                auto it = atomicWeights.find(symbol);
                if (it == atomicWeights.end()) {
                    cout << "UNKNOWN\n";
                    goto nextLine;
                }
                int repeat = 1;
                if (i < n && isdigit(line[i])) {
                    repeat = 0;
                    while (i < n && isdigit(line[i])) {
                        repeat = repeat * 10 + (line[i++] - '0');
                    }
                }
                totalWeight += static_cast<long long>(it->second) * repeat;
            } else if (line[i] == '(') {
                int balance = 1;
                int start = ++i;
                while (balance != 0) {
                    if (line[i] == '(') balance++;
                    else if (line[i] == ')') balance--;
                    i++;
                }
                string subFormula = line.substr(start, i - start - 1);
                int repeat = 1;
                if (i < n && isdigit(line[i])) {
                    repeat = 0;
                    while (i < n && isdigit(line[i])) {
                        repeat = repeat * 10 + (line[i++] - '0');
                    }
                }
                // Recursively calculate the weight of the subformula
                string tempStream = subFormula + "\n0\n";
                istringstream temp(tempStream);
                string tempLine;
                while (getline(temp, tempLine)) {
                    if (tempLine == "0") break;
                    long long subWeight = 0;
                    int m = tempLine.size();
                    for (int j = 0; j < m;) {
                        if (isupper(tempLine[j])) {
                            string symbol(1, tempLine[j++]);
                            if (j < m && islower(tempLine[j])) {
                                symbol += tempLine[j++];
                            }
                            auto it = atomicWeights.find(symbol);
                            if (it == atomicWeights.end()) {
                                cout << "UNKNOWN\n";
                                goto nextLine;
                            }
                            int subRepeat = 1;
                            if (j < m && isdigit(tempLine[j])) {
                                subRepeat = 0;
                                while (j < m && isdigit(tempLine[j])) {
                                    subRepeat = subRepeat * 10 + (tempLine[j++] - '0');
                                }
                            }
                            subWeight += static_cast<long long>(it->second) * subRepeat;
                        } else if (tempLine[j] == '(') {
                            int balance = 1;
                            int subStart = ++j;
                            while (balance != 0) {
                                if (tempLine[j] == '(') balance++;
                                else if (tempLine[j] == ')') balance--;
                                j++;
                            }
                            string subSubFormula = tempLine.substr(subStart, j - subStart - 1);
                            int subRepeat = 1;
                            if (j < m && isdigit(tempLine[j])) {
                                subRepeat = 0;
                                while (j < m && isdigit(tempLine[j])) {
                                    subRepeat = subRepeat * 10 + (tempLine[j++] - '0');
                                }
                            }
                            // Recursively calculate the weight of the subsubformula
                            string subTempStream = subSubFormula + "\n0\n";
                            istringstream subTemp(subTempStream);
                            string subTempLine;
                            while (getline(subTemp, subTempLine)) {
                                if (subTempLine == "0") break;
                                long long subSubWeight = 0;
                                int k = subTempLine.size();
                                for (int l = 0; l < k;) {
                                    if (isupper(subTempLine[l])) {
                                        string symbol(1, subTempLine[l++]);
                                        if (l < k && islower(subTempLine[l])) {
                                            symbol += subTempLine[l++];
                                        }
                                        auto it = atomicWeights.find(symbol);
                                        if (it == atomicWeights.end()) {
                                            cout << "UNKNOWN\n";
                                            goto nextLine;
                                        }
                                        int subSubRepeat = 1;
                                        if (l < k && isdigit(subTempLine[l])) {
                                            subSubRepeat = 0;
                                            while (l < k && isdigit(subTempLine[l])) {
                                                subSubRepeat = subSubRepeat * 10 + (subTempLine[l++] - '0');
                                            }
                                        }
                                        subSubWeight += static_cast<long long>(it->second) * subSubRepeat;
                                    } else if (subTempLine[l] == '(') {
                                        // This case should not occur in the current implementation
                                        // as we only handle balanced parentheses.
                                        // If it occurs, it means there is an error in the input.
                                    }
                                }
                                subWeight += subSubWeight * subRepeat;
                            }
                        }
                    }
                    totalWeight += subWeight * repeat;
                }
            }
        }
        cout << totalWeight << "\n";
nextLine:;
    }
}
