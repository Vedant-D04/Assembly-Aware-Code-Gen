#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>
#include <stack>

using namespace std;

unordered_map<string, int> atomWeights;
stack<pair<string, int>> st;

int getWeight(const string& formula) {
    int weight = 0;
    string currentAtom;
    for (size_t i = 0; i < formula.size(); ++i) {
        char c = formula[i];
        if (isupper(c)) {
            if (!currentAtom.empty()) {
                weight += atomWeights[currentAtom] * st.top().second;
                currentAtom.clear();
            }
            currentAtom += c;
            if (i + 1 < formula.size() && islower(formula[i + 1])) {
                currentAtom += formula[++i];
            }
        } else if (isdigit(c)) {
            int count = c - '0';
            if (i + 1 < formula.size() && isdigit(formula[i + 1])) {
                count = count * 10 + (formula[++i] - '0');
            }
            st.push({currentAtom, count});
            currentAtom.clear();
        } else if (c == '(') {
            st.push({"", 1});
        } else if (c == ')') {
            int count = st.top().second;
            st.pop();
            while (!st.empty() && !st.top().first.empty()) {
                weight += atomWeights[st.top().first] * st.top().second * count;
                st.pop();
            }
            if (!st.empty() && st.top().first.empty()) {
                st.top().second *= count;
            }
        }
    }
    if (!currentAtom.empty()) {
        weight += atomWeights[currentAtom] * st.top().second;
    }
    return weight;
}

int main() {
    string line;
    while (getline(cin, line) && line != "END_OF_FIRST_PART") {
        size_t spacePos = line.find(' ');
        string symbol = line.substr(0, spacePos);
        int weight = stoi(line.substr(spacePos + 1));
        atomWeights[symbol] = weight;
    }

    while (getline(cin, line) && line != "0") {
        if (atomWeights.count(line.substr(0, 1)) > 0 || (line.size() > 1 && atomWeights.count(line.substr(0, 2)) > 0)) {
            st.push({"", 1});
            int weight = getWeight(line);
            if (weight > 0) {
                cout << weight << endl;
            } else {
                cout << "UNKNOWN" << endl;
            }
            while (!st.empty()) {
                st.pop();
            }
        } else {
            cout << "UNKNOWN" << endl;
        }
    }

    return 0;
}
