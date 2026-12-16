#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>

using namespace std;

int main() {
    unordered_map<string, int> atomic_weights;
    string line;

    // Read atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        size_t pos = line.find(' ');
        string symbol = line.substr(0, pos);
        int weight = stoi(line.substr(pos + 1));
        atomic_weights[symbol] = weight;
    }

    // Process molecular formulas
    while (getline(cin, line)) {
        if (line == "0") break;
        long long weight = 0;
        bool unknown = false;
        int i = 0, n = line.size();

        while (i < n) {
            if (isupper(line[i])) {
                string symbol(1, line[i++]);
                if (i < n && islower(line[i])) {
                    symbol += line[i++];
                }
                auto it = atomic_weights.find(symbol);
                if (it == atomic_weights.end()) {
                    unknown = true;
                    break;
                }
                int repeat = 1;
                if (i < n && line[i] == '(') {
                    int open = 1, j = i + 1;
                    while (open > 0) {
                        if (line[j] == '(') open++;
                        else if (line[j] == ')') open--;
                        j++;
                    }
                    repeat = stoi(line.substr(i + 1, j - i - 2));
                    i = j;
                } else if (i < n && isdigit(line[i])) {
                    repeat = stoi(line.substr(i));
                    while (i < n && isdigit(line[i])) i++;
                }
                weight += (long long)it->second * repeat;
            } else if (line[i] == '(') {
                int open = 1, j = i + 1;
                while (open > 0) {
                    if (line[j] == '(') open++;
                    else if (line[j] == ')') open--;
                    j++;
                }
                string subformula = line.substr(i + 1, j - i - 2);
                int repeat = 1;
                if (j < n && isdigit(line[j])) {
                    repeat = stoi(line.substr(j));
                    while (j < n && isdigit(line[j])) j++;
                }
                long long subweight = 0;
                int k = 0, m = subformula.size();
                while (k < m) {
                    if (isupper(subformula[k])) {
                        string symbol(1, subformula[k++]);
                        if (k < m && islower(subformula[k])) {
                            symbol += subformula[k++];
                        }
                        auto it = atomic_weights.find(symbol);
                        if (it == atomic_weights.end()) {
                            unknown = true;
                            break;
                        }
                        int subrepeat = 1;
                        if (k < m && subformula[k] == '(') {
                            int subopen = 1, l = k + 1;
                            while (subopen > 0) {
                                if (subformula[l] == '(') subopen++;
                                else if (subformula[l] == ')') subopen--;
                                l++;
                            }
                            subrepeat = stoi(subformula.substr(k + 1, l - k - 2));
                            k = l;
                        } else if (k < m && isdigit(subformula[k])) {
                            subrepeat = stoi(subformula.substr(k));
                            while (k < m && isdigit(subformula[k])) k++;
                        }
                        subweight += (long long)it->second * subrepeat;
                    } else if (subformula[k] == '(') {
                        int subopen = 1, l = k + 1;
                        while (subopen > 0) {
                            if (subformula[l] == '(') subopen++;
                            else if (subformula[l] == ')') subopen--;
                            l++;
                        }
                        string subsubformula = subformula.substr(k + 1, l - k - 2);
                        int subrepeat = 1;
                        if (l < m && isdigit(subformula[l])) {
                            subrepeat = stoi(subformula.substr(l));
                            while (l < m && isdigit(subformula[l])) l++;
                        }
                        long long subsubweight = 0;
                        int p = 0, o = subsubformula.size();
                        while (p < o) {
                            if (isupper(subsubformula[p])) {
                                string symbol(1, subsubformula[p++]);
                                if (p < o && islower(subsubformula[p])) {
                                    symbol += subsubformula[p++];
                                }
                                auto it = atomic_weights.find(symbol);
                                if (it == atomic_weights.end()) {
                                    unknown = true;
                                    break;
                                }
                                int subsubrepeat = 1;
                                if (p < o && subsubformula[p] == '(') {
                                    int subsubopen = 1, q = p + 1;
                                    while (subsubopen > 0) {
                                        if (subsubformula[q] == '(') subsubopen++;
                                        else if (subsubformula[q] == ')') subsubopen--;
                                        q++;
                                    }
                                    subsubrepeat = stoi(subsubformula.substr(p + 1, q - p - 2));
                                    p = q;
                                } else if (p < o && isdigit(subsubformula[p])) {
                                    subsubrepeat = stoi(subsubformula.substr(p));
                                    while (p < o && isdigit(subsubformula[p])) p++;
                                }
                                subsubweight += (long long)it->second * subsubrepeat;
                            } else if (subsubformula[p] == '(') {
                                cout << "Error: Nested parentheses not supported." << endl;
                                return 1;
                            }
                        }
                        subweight += subsubweight * subrepeat;
                    }
                }
                weight += subweight * repeat;
                i = j;
            }
        }

        if (unknown) {
            cout << "UNKNOWN" << endl;
        } else {
            cout << weight << endl;
        }
    }

    return 0;
}
