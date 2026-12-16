#include <iostream>
#include <unordered_map>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, int> atomic_weights;
    string symbol;
    int weight;

    while (cin >> symbol && symbol != "END_OF_FIRST_PART") {
        cin >> weight;
        atomic_weights[symbol] = weight;
    }

    string formula;
    while (cin >> formula && formula != "0") {
        long long total_weight = 0;
        bool unknown = false;
        int i = 0, len = formula.size();

        while (i < len) {
            if (isupper(formula[i])) {
                string atom;
                atom += formula[i++];
                if (i < len && islower(formula[i])) {
                    atom += formula[i++];
                }
                auto it = atomic_weights.find(atom);
                if (it == atomic_weights.end()) {
                    unknown = true;
                    break;
                }
                total_weight += it->second;

                if (i < len && isdigit(formula[i])) {
                    int count = 0;
                    while (i < len && isdigit(formula[i])) {
                        count = count * 10 + (formula[i++] - '0');
                    }
                    total_weight *= count;
                }
            } else if (formula[i] == '(') {
                int open_count = 1;
                int start = ++i;
                while (open_count > 0) {
                    if (formula[i] == '(') {
                        open_count++;
                    } else if (formula[i] == ')') {
                        open_count--;
                    }
                    i++;
                }
                long long sub_weight = 0;
                for (int j = start; j < i - 1; j++) {
                    j--;
                    if (isupper(formula[j])) {
                        string atom;
                        atom += formula[j++];
                        if (j < i - 1 && islower(formula[j])) {
                            atom += formula[j++];
                        }
                        auto it = atomic_weights.find(atom);
                        if (it == atomic_weights.end()) {
                            unknown = true;
                            break;
                        }
                        sub_weight += it->second;

                        if (j < i - 1 && isdigit(formula[j])) {
                            int count = 0;
                            while (j < i - 1 && isdigit(formula[j])) {
                                count = count * 10 + (formula[j++] - '0');
                            }
                            sub_weight *= count;
                        }
                    }
                }
                if (unknown) break;
                total_weight += sub_weight;

                if (i < len && isdigit(formula[i])) {
                    int count = 0;
                    while (i < len && isdigit(formula[i])) {
                        count = count * 10 + (formula[i++] - '0');
                    }
                    total_weight *= count;
                }
            }
        }

        if (unknown) {
            cout << "UNKNOWN\n";
        } else {
            cout << total_weight << "\n";
        }
    }

    return 0;
}
