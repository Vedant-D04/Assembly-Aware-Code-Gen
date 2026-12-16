#include <iostream>
#include <cstring>
#include <climits>
using namespace std;

void north(int* faces) {
    // Rotate the dice north: top -> back, front -> top, right -> right, left -> left, back -> bottom, bottom -> front
    int tmp = faces[1];
    faces[1] = faces[2];
    faces[2] = faces[6];
    faces[6] = faces[5];
    faces[5] = faces[4];
    faces[4] = tmp;
}

void west(int* faces) {
    // Rotate the dice west: top -> left, front -> front, right -> top, left -> bottom, back -> back, bottom -> right
    int tmp = faces[1];
    faces[1] = faces[4];
    faces[4] = faces[6];
    faces[6] = faces[3];
    faces[3] = tmp;
}

bool check(int* faces, int* target) {
    int tmp[7];
    memcpy(tmp, faces, sizeof(tmp));
    tmp[1] = INT_MAX; // Mark the top face as visited

    for (int i = 0; i < 4; ++i) { // Check all possible orientations
        while (tmp[2] != INT_MAX) {
            north(tmp);
        }
        tmp[2] = faces[1]; // Reset the front face
        if (memcmp(tmp, target, sizeof(tmp)) == 0) {
            return true;
        }
        west(tmp); // Rotate to the next orientation
    }
    return false;
}

bool dice(int *faces, int *target) {
    for (int i = 1; i < 7; ++i) {
        if (faces[i] == target[2] && check(faces, target)) {
            return true;
        }
    }
    return false;
}

int main() {
    int diceNum;
    cin >> diceNum;

    int faces[100][7];

    for (int i = 0; i < diceNum; ++i) {
        for (int j = 1; j < 7; ++j) {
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
