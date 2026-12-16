#include <iostream>
#include <unordered_map>
#include <stack>
#include <string>

using namespace std;

unordered_map<string, int> atomic_weights;
stack<pair<string, int>> formula_stack;

int parse_number(const string& s, int start) {
    int num = 0;
    while (start < s.size() && isdigit(s[start])) {
        num = num * 10 + (s[start] - '0');
        ++start;
    }
    return num;
}

void process_formula(const string& formula) {
    int i = 0;
    while (i < formula.size()) {
        if (isalpha(formula[i])) {
            string symbol(1, formula[i++]);
            if (i < formula.size() && islower(formula[i])) {
                symbol += formula[i++];
            }
            int count = 1;
            if (i < formula.size() && isdigit(formula[i])) {
                count = parse_number(formula, i);
            }
            formula_stack.push({symbol, count});
        } else if (formula[i] == '(') {
            formula_stack.push({"(", 0});
            ++i;
        } else if (formula[i] == ')') {
            stack<pair<string, int>> temp_stack;
            ++i;
            int repeat_count = 1;
            if (i < formula.size() && isdigit(formula[i])) {
                repeat_count = parse_number(formula, i);
            }
            while (!formula_stack.empty() && formula_stack.top().first != "(") {
                auto [symbol, count] = formula_stack.top();
                formula_stack.pop();
                temp_stack.push({symbol, count * repeat_count});
            }
            formula_stack.pop(); // Remove the '('
            while (!temp_stack.empty()) {
                formula_stack.push(temp_stack.top());
                temp_stack.pop();
            }
        }
    }
}

int calculate_weight() {
    int total_weight = 0;
    while (!formula_stack.empty()) {
        auto [symbol, count] = formula_stack.top();
        formula_stack.pop();
        if (atomic_weights.find(symbol) != atomic_weights.end()) {
            total_weight += atomic_weights[symbol] * count;
        }
    }
    return total_weight;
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
        formula_stack = {};
        process_formula(line);
        int weight = calculate_weight();
        if (weight == 0) {
            cout << "UNKNOWN\n";
        } else {
            cout << weight << "\n";
        }
    }

    return 0;
}
