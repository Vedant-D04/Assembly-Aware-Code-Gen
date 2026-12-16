#include <iostream>
#include <string.h>
#include <limits.h>
using namespace std;

void north(int* faces) {
    int tmp[7];
    tmp[5] = faces[1];
    tmp[1] = faces[2];
    tmp[3] = faces[3];
    tmp[4] = faces[4];
    tmp[6] = faces[5];
    tmp[2] = faces[6];
    for (int i = 1; i < 7; ++i) {
        faces[i] = tmp[i];
    }
}

void west(int* faces) {
    int tmp[7];
    tmp[4] = faces[1];
    tmp[2] = faces[2];
    tmp[1] = faces[3];
    tmp[6] = faces[4];
    tmp[5] = faces[5];
    tmp[3] = faces[6];
    for (int i = 1; i < 7; ++i) {
        faces[i] = tmp[i];
    }
}

bool check(int* faces, int* target, int frontNum) {
    int tmp[7];
    for (int i = 1; i < 7; ++i) {
        tmp[i] = faces[i];
    }
    tmp[frontNum] = INT_MAX;

    if (frontNum == 3 || frontNum == 4) {
        west(tmp);
    }

    while (true) {
        north(tmp);
        if (tmp[2] == INT_MAX) break;
    }
    tmp[2] = faces[frontNum];

    for (int i = 1; i < 7; ++i) {
        if (tmp[i] != target[i]) break;
        if (i == 6) return true;
    }

    for (int i = 0; i < 3; ++i) {
        west(tmp);
        for (int j = 1; j < 7; ++j) {
            if (tmp[j] != target[j]) break;
            if (j == 6) return true;
        }
    }

    return false;
}

bool dice(int *faces, int *target, int front) {
    for (int i = 1; i < 7; ++i) {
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
        for (int j = 1; j < 7; ++j) {
            cin >> faces[i][j];
        }
    }

    for (int i = 0; i < (diceNum - 1); ++i) {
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
