#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void north(vector<int>& faces) {
    int tmp = faces[1];
    faces[1] = faces[2];
    faces[2] = faces[6];
    faces[6] = faces[5];
    faces[5] = tmp;
}

void west(vector<int>& faces) {
    int tmp = faces[1];
    faces[1] = faces[3];
    faces[3] = faces[6];
    faces[6] = faces[4];
    faces[4] = tmp;
}

bool check(const vector<int>& faces, const vector<int>& target, int frontNum) {
    vector<int> tmp = faces;
    tmp[frontNum] = 101; // Set to an invalid value

    if (frontNum == 3 || frontNum == 4) west(tmp);

    for (int i = 0; i < 4; ++i) {
        north(tmp);
        if (tmp[2] == 101) break;
    }
    tmp[2] = faces[frontNum];

    for (int i = 0; i < 6; ++i) {
        if (tmp[i] != target[i]) return false;
    }

    for (int i = 0; i < 3; ++i) {
        west(tmp);
        for (int j = 0; j < 6; ++j) {
            if (tmp[j] != target[j]) break;
            if (j == 5) return true;
        }
    }

    return false;
}

bool dice(const vector<int>& faces, const vector<int>& target, int front) {
    for (int i = 0; i < 6; ++i) {
        if (faces[i] == front) {
            if (check(faces, target, i)) return true;
        }
    }
    return false;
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
            if (dice(faces[j], faces[i], faces[i][2])) {
                cout << "No" << '\n';
                return 0;
            }
        }
    }

    cout << "Yes" << '\n';
    return 0;
}
