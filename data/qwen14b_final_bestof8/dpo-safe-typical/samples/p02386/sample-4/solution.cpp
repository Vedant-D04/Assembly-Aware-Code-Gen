#include <iostream>
#include <vector>
using namespace std;

void north(vector<int>& faces) {
    swap(faces[1], faces[5]);
    swap(faces[1], faces[2]);
    swap(faces[5], faces[6]);
}

void west(vector<int>& faces) {
    swap(faces[1], faces[4]);
    swap(faces[1], faces[3]);
    swap(faces[4], faces[6]);
}

bool check(const vector<int>& faces, const vector<int>& target) {
    vector<int> tmp = faces;
    tmp[0] = INT_MAX; // Mark the current front face

    if (faces[3] == INT_MAX || faces[4] == INT_MAX) west(tmp);

    while (tmp[2] != INT_MAX) {
        north(tmp);
    }
    tmp[2] = faces[0]; // Restore the front face

    for (int i = 1; i <= 6; ++i) {
        if (tmp[i] != target[i]) return false;
    }

    for (int i = 0; i < 3; ++i) {
        west(tmp);
        for (int j = 1; j <= 6; ++j) {
            if (tmp[j] != target[j]) break;
            if (j == 6) return true;
        }
    }

    return false;
}

bool dice(const vector<int>& faces1, const vector<int>& faces2) {
    for (int i = 1; i <= 6; ++i) {
        if (faces1[i] == faces2[2]) {
            vector<int> tmp = faces1;
            tmp[0] = i; // Mark the current front face
            if (check(tmp, faces2)) return true;
        }
    }
    return false;
}

int main() {
    int diceNum;
    cin >> diceNum;

    vector<vector<int>> faces(diceNum, vector<int>(7));
    for (int i = 0; i < diceNum; ++i) {
        for (int j = 1; j <= 6; ++j) {
            cin >> faces[i][j];
        }
    }

    for (int i = 0; i < diceNum - 1; ++i) {
        for (int j = i + 1; j < diceNum; ++j) {
            if (dice(faces[i], faces[j])) {
                cout << "No" << '\n';
                return 0;
            }
        }
    }

    cout << "Yes" << '\n';
    return 0;
}
