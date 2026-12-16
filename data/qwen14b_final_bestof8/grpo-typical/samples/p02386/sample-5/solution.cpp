#include <iostream>
#include <cstring>
#include <climits>
using namespace std;

inline void north(int* faces) {
    int tmp[7];
    tmp[5] = faces[1];
    tmp[1] = faces[2];
    tmp[3] = faces[3];
    tmp[4] = faces[4];
    tmp[6] = faces[5];
    tmp[2] = faces[6];
    memcpy(faces, tmp, sizeof(tmp));
}

inline void west(int* faces) {
    int tmp[7];
    tmp[4] = faces[1];
    tmp[2] = faces[2];
    tmp[1] = faces[3];
    tmp[6] = faces[4];
    tmp[5] = faces[5];
    tmp[3] = faces[6];
    memcpy(faces, tmp, sizeof(tmp));
}

bool check(int* faces, int* target, int frontNum) {
    int tmp[7];
    for (int i = 1; i < 7; i++) {
        tmp[i] = faces[i];
    }
    tmp[frontNum] = INT_MAX;

    if (frontNum == 3 || frontNum == 4) west(tmp);

    while (true) {
        north(tmp);
        if (tmp[2] == INT_MAX) break;
    }
    tmp[2] = faces[frontNum];

    for (int i = 1; i < 7; i++) {
        if (tmp[i] != target[i]) return false;
    }

    for (int i = 0; i < 3; i++) {
        west(tmp);
        for (int j = 1; j < 7; j++) {
            if (tmp[j] != target[j]) break;
            if (j == 6) return true;
        }
    }

    return false;
}

bool dice(int* faces, int* target, int front) {
    if (faces[1] == front && check(faces, target, 1)) return true;
    if (faces[2] == front && check(faces, target, 2)) return true;
    if (faces[3] == front && check(faces, target, 3)) return true;
    if (faces[4] == front && check(faces, target, 4)) return true;
    if (faces[5] == front && check(faces, target, 5)) return true;
    if (faces[6] == front && check(faces, target, 6)) return true;
    return false;
}

int main() {
    int diceNum;
    cin >> diceNum;

    int faces[100][7];

    for (int i = 0; i < diceNum; i++) {
        for (int j = 1; j < 7; j++) {
            cin >> faces[i][j];
        }
    }

    for (int i = 0; i < (diceNum - 1); i++) {
        for (int j = i + 1; j < diceNum; j++) {
            if (dice(faces[j], faces[i], faces[i][2])) {
                cout << "No" << '\n';
                return 0;
            }
        }
    }

    cout << "Yes" << '\n';
    return 0;
}
