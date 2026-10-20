#include <climits>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;

struct Cube {
    vector<string> faces;
};

bool operator==(const Cube& a, const Cube& b) {
    return a.faces == b.faces;
}

int minRepaints(const vector<Cube>& cubes) {
    int n = cubes.size();
    vector<vector<int>> rotations(24, vector<int>(6));
    int idx = 0;
    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < 4; ++j) {
            rotations[idx][0] = i;
            rotations[idx][1] = (i + 1) % 6;
            rotations[idx][2] = (i + 2) % 6;
            rotations[idx][3] = (i + 3) % 6;
            rotations[idx][4] = (i + 4) % 6;
            rotations[idx][5] = (i + 5) % 6;
            rotate(rotations[idx].begin() + 1, rotations[idx].begin() + 3, rotations[idx].end());
            ++idx;
        }
        rotate(rotations.begin() + idx - 4, rotations.begin() + idx, rotations.end());
    }

    unordered_map<string, int> colorMap;
    int colorCount = 0;
    vector<vector<int>> cubeColors(n, vector<int>(6));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 6; ++j) {
            if (colorMap.find(cubes[i].faces[j]) == colorMap.end()) {
                colorMap[cubes[i].faces[j]] = colorCount++;
            }
            cubeColors[i][j] = colorMap[cubes[i].faces[j]];
        }
    }

    int minPaints = INT_MAX;
    for (const auto& rotation : rotations) {
        vector<vector<int>> rotatedCubes(n, vector<int>(6));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < 6; ++j) {
                rotatedCubes[i][j] = cubeColors[i][rotation[j]];
            }
        }

        vector<int> targetColor(colorCount, 0);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < 6; ++j) {
                targetColor[rotatedCubes[i][j]]++;
            }
        }

        int maxColor = *max_element(targetColor.begin(), targetColor.end());
        int paints = n * 6 - maxColor;
        minPaints = min(minPaints, paints);
    }

    return minPaints;
}

int main() {
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;
        vector<Cube> cubes(n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < 6; ++j) {
                cin >> cubes[i].faces[j];
            }
        }
        cout << minRepaints(cubes) << endl;
    }
    return 0;
}
