#include <sstream>
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;

// Function to generate all rotations of a given octahedron
vector<vector<string>> generateRotations(const vector<string>& octahedron) {
    vector<vector<string>> rotations;
    vector<string> current = octahedron;
    for (int i = 0; i < 4; ++i) {
        // Rotate around the vertical axis
        rotations.push_back(current);
        rotate(current.begin(), current.begin() + 2, current.end());
        rotate(current.begin() + 2, current.begin() + 4, current.end());
        rotate(current.begin() + 4, current.begin() + 6, current.end());
        rotate(current.begin() + 6, current.begin() + 8, current.end());

        // Rotate around the horizontal axis
        for (int j = 0; j < 3; ++j) {
            rotations.push_back(current);
            rotate(current.begin(), current.begin() + 1, current.end());
            rotate(current.begin() + 1, current.begin() + 3, current.end());
            rotate(current.begin() + 3, current.begin() + 5, current.end());
            rotate(current.begin() + 5, current.begin() + 7, current.end());
            rotate(current.begin() + 7, current.begin() + 8, current.end());
        }
    }
    return rotations;
}

// Function to normalize an octahedron by finding its lexicographically smallest rotation
vector<string> normalize(const vector<string>& octahedron) {
    vector<vector<string>> rotations = generateRotations(octahedron);
    vector<string> minRotation = rotations[0];
    for (const auto& rotation : rotations) {
        if (rotation < minRotation) {
            minRotation = rotation;
        }
    }
    return minRotation;
}

int main() {
    string line;
    while (getline(cin, line)) {
        if (line.empty()) break;
        istringstream iss(line);
        vector<string> colors(8);
        for (int i = 0; i < 8; ++i) {
            iss >> colors[i];
        }

        // Generate all permutations of the colors
        vector<vector<string>> permutations;
        sort(colors.begin(), colors.end());
        do {
            permutations.push_back(colors);
        } while (next_permutation(colors.begin(), colors.end()));

        // Use a set to store unique normalized octahedra
        unordered_map<string, int> uniqueOctahedra;
        for (const auto& perm : permutations) {
            vector<string> normalized = normalize(perm);
            string key;
            for (const auto& color : normalized) {
                key += color + " ";
            }
            uniqueOctahedra[key]++;
        }

        // Output the number of unique octahedra
        cout << uniqueOctahedra.size() << endl;
    }
    return 0;
}
