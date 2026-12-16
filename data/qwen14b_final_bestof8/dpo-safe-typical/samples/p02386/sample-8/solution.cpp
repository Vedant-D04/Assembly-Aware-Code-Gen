#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool check(vector<int>& faces1, vector<int>& faces2) {
    // Normalize the dice by rotating it so that the front face is 1
    auto min_face = min_element(faces1.begin(), faces1.end());
    rotate(faces1.begin(), min_face, faces1.end());

    // Check all possible rotations of the second dice
    for (int i = 0; i < 4; ++i) {
        if (faces1 == faces2) return false;
        rotate(faces2.begin() + 1, faces2.begin() + 2, faces2.begin() + 6);
    }
    return true;
}

int main() {
    int diceNum;
    cin >> diceNum;

    vector<vector<int>> faces(diceNum, vector<int>(6));

    for (int i = 0; i < diceNum; ++i) {
        for (int j = 0; j < 6; ++j) {
            cin >> faces[i][j];
        }
    }

    for (int i = 0; i < diceNum - 1; ++i) {
        for (int j = i + 1; j < diceNum; ++j) {
            if (!check(faces[i], faces[j])) {
                cout << "No" << '\n';
                return 0;
            }
        }
    }

    cout << "Yes" << '\n';
    return 0;
}
