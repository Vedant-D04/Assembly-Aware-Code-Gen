#include <iostream>
using namespace std;

void north(int* faces) {
    // Directly update the faces array without using a temporary array
    faces[5] = faces[1];
    faces[1] = faces[2];
    faces[6] = faces[5];
    faces[2] = faces[6];
}

void west(int* faces) {
    // Directly update the faces array without using a temporary array
    faces[4] = faces[1];
    faces[1] = faces[3];
    faces[6] = faces[4];
    faces[3] = faces[6];
}

bool check(int* faces, int* target, int frontNum) {
    // Update the front face to a sentinel value
    int temp = faces[frontNum];
    faces[frontNum] = INT_MAX;

    // Perform rotations and check against target
    for (int i = 0; i < 4; ++i) {
        north(faces);
        if (faces[2] == INT_MAX) break;
        if (faces[1] == target[1] && faces[2] == target[2] && faces[3] == target[3] &&
            faces[4] == target[4] && faces[5] == target[5] && faces[6] == target[6]) {
            faces[frontNum] = temp;
            return true;
        }
    }

    // Restore the front face
    faces[frontNum] = temp;

    return false;
}

bool dice(int *faces, int *target, int front) {
    for (int i = 1; i <= 6; ++i) {
        if (faces[i] == front) {
            if (check(faces, target, i)) return true;
        }
    }
    return false;
}

int main() {
    int diceNum;
    cin >> diceNum;

    int faces[100][7];

    for (int i = 0; i < diceNum; ++i) {
        for (int j = 1; j <= 6; ++j) {
            cin >> faces[i][j];
        }
    }

    for (int i = 0; i < diceNum - 1; ++i) {
        for (int j = i + 1; j < diceNum; ++j) {
            if (dice(faces[j], faces[i], faces[i][2])) {
                cout << "No\n";
                return 0;
            }
        }
    }

    cout << "Yes\n";

    return 0;
}
