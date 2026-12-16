#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void rotate_dice(vector<int>& dice) {
    vector<int> tmp = dice;
    tmp[0] = dice[1]; // top(1) to front(2)
    tmp[1] = dice[5]; // bottom(6) to top(1)
    tmp[2] = dice[2]; // front(2) to right(3)
    tmp[3] = dice[4]; // left(4) to bottom(6)
    tmp[4] = dice[3]; // right(3) to left(4)
    tmp[5] = dice[0]; // back(5) to bottom(6)
    dice = tmp;
}

bool check_dice(const vector<int>& dice1, const vector<int>& dice2) {
    for (int i = 0; i < 4; ++i) {
        rotate_dice(dice1);
        if (dice1 == dice2) return false;
        for (int j = 0; j < 4; ++j) {
            rotate_dice(dice1);
            if (dice1 == dice2) return false;
        }
    }
    return true;
}

int main() {
    int n;
    cin >> n;
    vector<vector<int>> dice(n, vector<int>(6));
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 6; ++j) {
            cin >> dice[i][j];
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (!check_dice(dice[i], dice[j])) {
                cout << "No" << endl;
                return 0;
            }
        }
    }

    cout << "Yes" << endl;
    return 0;
}
