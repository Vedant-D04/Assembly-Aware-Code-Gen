#include <iostream>
using namespace std;

void rotateNorth(int* faces) {
    // Rotate the dice 90 degrees north
    int tmp[7] = {0};
    tmp[1] = faces[6];
    tmp[2] = faces[1];
    tmp[3] = faces[4];
    tmp[4] = faces[3];
    tmp[5] = faces[2];
    tmp[6] = faces[5];
    memcpy(faces, tmp, sizeof(tmp));
}

void rotateWest(int* faces) {
    // Rotate the dice 90 degrees west
    int tmp[7] = {0};
    tmp[1] = faces[4];
    tmp[2] = faces[2];
    tmp[3] = faces[1];
    tmp[4] = faces[6];
    tmp[5] = faces[5];
    tmp[6] = faces[3];
    memcpy(faces, tmp, sizeof(tmp));
}

bool areEqual(int* faces1, int* faces2) {
    for (int i = 1; i <= 6; ++i) {
        bool found = false;
        for (int j = 0; j < 4; ++j) {
            if (faces1[i] == faces2[1]) {
                found = true;
                break;
            }
            rotateNorth(faces2);
        }
        if (!found) {
            return false;
        }
        rotateWest(faces2);
    }
    return true;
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
            if (areEqual(faces[i], faces[j])) {
                cout << "No" << endl;
                return 0;
            }
        }
    }
    cout << "Yes" << endl;
    return 0;
}
