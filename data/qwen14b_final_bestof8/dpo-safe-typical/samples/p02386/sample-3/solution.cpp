#include <iostream>
#include <algorithm>
using namespace std;

void north(int* faces) {
    int tmp = faces[1];
    faces[1] = faces[2];
    faces[2] = faces[6];
    faces[6] = faces[5];
    faces[5] = tmp;
}

void west(int* faces) {
    int tmp = faces[1];
    faces[1] = faces[3];
    faces[3] = faces[6];
    faces[6] = faces[4];
    faces[4] = tmp;
}

bool check(int* faces, int* target, int frontNum) {
    if (frontNum == 3 || frontNum == 4) west(faces);

    for (int i = 0; i < 4; ++i) {
        north(faces);
        if (equal(faces + 1, faces + 7, target + 1)) return true;
    }

    return false;
}

bool dice(int* faces, int* target, int front) {
    for (int i = 1; i <= 6; ++i) {
        if (faces[i] == front && check(faces, target, i)) return true;
    }
    return false;
}

int main() {
    int diceNum;
    cin >> diceNum;

    int faces[100][7];

    for (int i = 0; i < diceNum; i++) {
        for (int j = 1; j <= 6; j++) {
            cin >> faces[i][j];
        }
    }

    for (int i = 0; i < diceNum - 1; i++) {
        for (int j = i + 1; j < diceNum; j++) {
            if (dice(faces[i], faces[j], faces[j][2])) {
                cout << "No" << '\n';
                return 0;
            }
        }
    }

    cout << "Yes" << '\n';
    return 0;
}
