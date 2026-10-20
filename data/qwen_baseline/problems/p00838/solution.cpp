#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <array>

using namespace std;

constexpr int kNumColors = 6;
constexpr int kNumFaces = 6;
constexpr int kMaxCubes = 4;

struct Cube {
    array<string, kNumFaces> faces;
};

bool operator==(const Cube& lhs, const Cube& rhs) {
    return lhs.faces == rhs.faces;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;

        vector<Cube> cubes(n);
        for (auto& cube : cubes) {
            for (auto& face : cube.faces) {
                cin >> face;
            }
        }

        int min_repaints = kNumFaces * n;
        for (int i = 0; i < kNumFaces; ++i) {
            for (int j = 0; j < kNumFaces; ++j) {
                for (int k = 0; k < kNumFaces; ++k) {
                    for (int l = 0; l < kNumFaces; ++l) {
                        for (int m = 0; m < kNumFaces; ++m) {
                            int repaints = 0;
                            for (int c = 0; c < n; ++c) {
                                Cube rotated_cube = cubes[c];
                                rotate(rotated_cube.faces.begin(), rotated_cube.faces.begin() + i, rotated_cube.faces.end());
                                reverse(rotated_cube.faces.begin(), rotated_cube.faces.begin() + j);
                                reverse(rotated_cube.faces.begin() + j, rotated_cube.faces.end());
                                reverse(rotated_cube.faces.begin() + k, rotated_cube.faces.end());
                                reverse(rotated_cube.faces.begin() + l, rotated_cube.faces.end());
                                reverse(rotated_cube.faces.begin() + m, rotated_cube.faces.end());
                                for (int f = 0; f < kNumFaces; ++f) {
                                    if (rotated_cube.faces[f] != cubes[0].faces[f]) {
                                        ++repaints;
                                    }
                                }
                            }
                            min_repaints = min(min_repaints, repaints);
                        }
                    }
                }
            }
        }

        cout << min_repaints << '\n';
    }

    return 0;
}
