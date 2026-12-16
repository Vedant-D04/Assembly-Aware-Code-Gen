#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

using namespace std;

// Function to generate all possible orientations of a die
vector<vector<int>> generateOrientations(const vector<int>& die) {
    vector<vector<int>> orientations;
    // Generate all rotations of the die
    for (int i = 0; i < 6; ++i) {
        vector<int> rotated;
        for (int j = 0; j < 6; ++j) {
            rotated.push_back(die[(j + i) % 6]);
        }
        // Generate all reflections of the rotated die
        orientations.push_back(rotated);
        reverse(rotated.begin(), rotated.end());
        orientations.push_back(rotated);
    }
    return orientations;
}

int main() {
    int n;
    cin >> n;
    vector<vector<int>> dice(n, vector<int>(6));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 6; ++j) {
            cin >> dice[i][j];
        }
    }

    unordered_set<string> uniqueDices;
    for (const auto& die : dice) {
        auto orientations = generateOrientations(die);
        string minOrientation;
        for (const auto& orientation : orientations) {
            string orientationStr;
            for (int face : orientation) {
                orientationStr += to_string(face) + ' ';
            }
            if (minOrientation.empty() || orientationStr < minOrientation) {
                minOrientation = orientationStr;
            }
        }
        if (uniqueDices.find(minOrientation) != uniqueDices.end()) {
            cout << "No";
            return 0;
        }
        uniqueDices.insert(minOrientation);
    }

    cout << "Yes";
    return 0;
}
