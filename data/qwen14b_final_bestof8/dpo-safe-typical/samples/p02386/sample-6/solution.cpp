#include <iostream>
#include <algorithm>
using namespace std;

struct Dice {
    int faces[7];
};

bool operator==(const Dice& a, const Dice& b) {
    for (int i = 1; i <= 6; ++i) {
        if (a.faces[i] != b.faces[i]) return false;
    }
    return true;
}

void north(Dice& d) {
    int tmp = d.faces[1];
    d.faces[1] = d.faces[2];
    d.faces[2] = d.faces[6];
    d.faces[6] = d.faces[5];
    d.faces[5] = tmp;
}

void west(Dice& d) {
    int tmp = d.faces[1];
    d.faces[1] = d.faces[4];
    d.faces[4] = d.faces[6];
    d.faces[6] = d.faces[3];
    d.faces[3] = tmp;
}

void normalize(Dice& d) {
    int minFace = *min_element(d.faces + 1, d.faces + 7);
    for (int i = 1; i <= 6; ++i) {
        if (d.faces[i] == minFace) {
            for (int j = 0; j < i - 1; ++j) west(d);
            break;
        }
    }
    while (d.faces[2] != minFace) north(d);
}

bool areAllDifferent(const Dice* dices, int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            Dice d1 = dices[i];
            Dice d2 = dices[j];
            normalize(d1);
            normalize(d2);
            if (d1 == d2) return false;
        }
    }
    return true;
}

int main() {
    int n;
    cin >> n;
    Dice dices[100];
    for (int i = 0; i < n; ++i) {
        for (int j = 1; j <= 6; ++j) {
            cin >> dices[i].faces[j];
        }
    }
    if (areAllDifferent(dices, n)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
