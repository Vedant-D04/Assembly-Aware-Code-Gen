#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void rotateNorth(vector<int>& faces) {
    int tmp = faces[1];
    faces[1] = faces[2];
    faces[2] = faces[6];
    faces[6] = faces[5];
    faces[5] = tmp;
}

void rotateWest(vector<int>& faces) {
    int tmp = faces[1];
    faces[1] = faces[4];
    faces[4] = faces[6];
    faces[6] = faces[3];
    faces[3] = tmp;
}

bool checkDice(const vector<int>& dice1, const vector<int>& dice2) {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (dice1 == dice2) return true;
            rotateNorth(dice2);
        }
        rotateWest(dice2);
    }
    return false;
}

int main() {
    int n;
    cin >> n;
    vector<vector<int>> dices(n, vector<int>(6));
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 6; ++j) {
            cin >> dices[i][j];
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (checkDice(dices[i], dices[j])) {
                cout << "No" << endl;
                return 0;
            }
        }
    }

    cout << "Yes" << endl;
    return 0;
}
