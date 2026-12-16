#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>

using namespace std;

unordered_map<string, int> atomic_weights;

int parse_number(const string& str, int& pos) {
    int num = 0;
    while (pos < str.size() && isdigit(str[pos])) {
        num = num * 10 + (str[pos] - '0');
        ++pos;
    }
    return num;
}

int calculate_weight(const string& formula) {
    int pos = 0;
    int weight = 0;
    while (pos < formula.size()) {
        if (isalpha(formula[pos])) {
            string symbol;
            if (isupper(formula[pos])) {
                symbol += formula[pos++];
                if (pos < formula.size() && islower(formula[pos])) {
                    symbol += formula[pos++];
                }
            }
            auto it = atomic_weights.find(symbol);
            if (it == atomic_weights.end()) {
                return -1; // UNKNOWN
            }
            int count = 1;
            if (pos < formula.size() && isdigit(formula[pos])) {
                count = parse_number(formula, pos);
            }
            weight += it->second * count;
        } else if (formula[pos] == '(') {
            ++pos;
            int sub_weight = calculate_weight(formula);
            if (sub_weight == -1) {
                return -1; // UNKNOWN
            }
            int count = 1;
            if (pos < formula.size() && isdigit(formula[pos])) {
                count = parse_number(formula, pos);
            }
            weight += sub_weight * count;
            if (pos < formula.size() && formula[pos] == ')') {
                ++pos;
            } else {
                return -1; // UNKNOWN
            }
        } else {
            ++pos; // Skip unexpected characters
        }
    }
    return weight;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    while (getline(cin, line) && line != "END_OF_FIRST_PART") {
        int space_pos = line.find(' ');
        string symbol = line.substr(0, space_pos);
        int weight = stoi(line.substr(space_pos + 1));
        atomic_weights[symbol] = weight;
    }

    while (getline(cin, line) && line != "0") {
        int weight = calculate_weight(line);
        if (weight == -1) {
            cout << "UNKNOWN\n";
        } else {
            cout << weight << "\n";
        }
    }

    return 0;
}
