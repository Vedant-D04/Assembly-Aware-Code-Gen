#include <iostream>
#include <unordered_map>
#include <string>
#include <regex>

using namespace std;

int main() {
    unordered_map<string, int> atomicWeights;
    string line;

    // Read the atomic table
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        size_t spacePos = line.find(' ');
        string symbol = line.substr(0, spacePos);
        int weight = stoi(line.substr(spacePos + 1));
        atomicWeights[symbol] = weight;
    }

    // Function to calculate molecular weight
    auto calculateWeight = [&](const string& formula) -> string {
        regex atomRegex(R"(([A-Z][a-z]*)|(\([^\)]*\)))");
        smatch match;
        int weight = 0;
        int i = 0;

        while (regex_search(formula.substr(i), match, atomRegex)) {
            string atom = match.str(1);
            string group = match.str(2);

            if (!atom.empty()) {
                int count = 1;
                if (i + match.length() < formula.size() && isdigit(formula[i + match.length()])) {
                    count = stoi(formula.substr(i + match.length(), 2));
                }
                if (atomicWeights.find(atom) != atomicWeights.end()) {
                    weight += atomicWeights[atom] * count;
                } else {
                    return "UNKNOWN";
                }
            } else if (!group.empty()) {
                string innerFormula = group.substr(1, group.size() - 2);
                string result = calculateWeight(innerFormula);
                if (result == "UNKNOWN") return "UNKNOWN";
                int count = 1;
                if (i + match.length() < formula.size() && isdigit(formula[i + match.length()])) {
                    count = stoi(formula.substr(i + match.length(), 2));
                }
                weight += stoi(result) * count;
            }

            i += match.position() + match.length();
        }

        return to_string(weight);
    };

    // Read and process each molecular formula
    while (getline(cin, line)) {
        if (line == "0") break;
        cout << calculateWeight(line) << endl;
    }

    return 0;
}
