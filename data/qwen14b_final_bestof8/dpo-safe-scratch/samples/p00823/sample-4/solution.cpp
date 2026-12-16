#include <iostream>
#include <unordered_map>
#include <string>
#include <regex>

using namespace std;

int main() {
    unordered_map<string, int> atomic_weights;
    string line;
    
    // Read atomic weights
    while (getline(cin, line)) {
        if (line == "END_OF_FIRST_PART") break;
        size_t space_pos = line.find(' ');
        string symbol = line.substr(0, space_pos);
        int weight = stoi(line.substr(space_pos + 1));
        atomic_weights[symbol] = weight;
    }
    
    // Regex to match atomic symbols and their counts
    regex atom_regex(R"((\([A-Za-z]+\)|[A-Za-z]{1,2})(\d*))");
    
    // Process each molecular formula
    while (getline(cin, line)) {
        if (line == "0") break;
        
        int total_weight = 0;
        smatch match;
        string::const_iterator search_start(line.cbegin());
        
        bool valid = true;
        while (regex_search(search_start, line.cend(), match, atom_regex)) {
            string atom = match[1].str();
            int count = match[2].str().empty() ? 1 : stoi(match[2].str());
            
            // If the atom is not in the atomic table, mark as invalid
            if (atomic_weights.find(atom) == atomic_weights.end()) {
                valid = false;
                break;
            }
            
            // Calculate weight for this part of the formula
            total_weight += atomic_weights[atom] * count;
            search_start = match.suffix().first;
        }
        
        // Output result based on validity
        if (valid) {
            cout << total_weight << endl;
        } else {
            cout << "UNKNOWN" << endl;
        }
    }
    
    return 0;
}
