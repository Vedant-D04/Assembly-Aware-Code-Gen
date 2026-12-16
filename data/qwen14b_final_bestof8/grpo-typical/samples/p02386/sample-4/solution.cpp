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
    faces[1] = faces[4];
    faces[4] = faces[6];
    faces[6] = faces[3];
    faces[3] = tmp;
}

bool check(int* faces, int* target) {
    for (int i = 1; i <= 6; ++i) {
        if (faces[i] == target[2]) {
            int tmp[7];
            for (int j = 1; j <= 6; ++j) tmp[j] = faces[j];
            tmp[2] = INT_MAX;

            if (i == 3 || i == 4) west(tmp);

            while (true) {
                north(tmp);
                if (tmp[2] == INT_MAX) break;
            }
            tmp[2] = faces[i];

            bool match = true;
            for (int j = 1; j <= 6; ++j) {
                if (tmp[j] != target[j]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;

            for (int k = 0; k < 3; ++k) {
                west(tmp);
                match = true;
                for (int j = 1; j <= 6; ++j) {
                    if (tmp[j] != target[j]) {
                        match = false;
                        break;
                    }
                }
                if (match) return true;
            }
        }
    }
    return false;
}

bool dice(int* faces, int* target) {
    for (int i = 1; i <= 6; ++i) {
        if (faces[i] == target[2] && check(faces, target)) return true;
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
            if (dice(faces[i], faces[j])) {
                cout << "No" << '\n';
                return 0;
            }
        }
    }

    cout << "Yes" << '\n';

    return 0;
}
