#include <iostream>
#include <string>
using namespace std;

bool canMove(int N, int A, int B, int C, int D, const string& S) {
    // Check if Snuke can move from A to C
    bool snukeCanMove = true;
    for (int i = A + 1; i <= C; ++i) {
        if (S[i - 1] == '#' || i == B) {
            snukeCanMove = false;
            break;
        }
    }

    // Check if Fnuke can move from B to D
    bool fnukeCanMove = true;
    for (int i = B + 1; i <= D; ++i) {
        if (S[i - 1] == '#' || i == A) {
            fnukeCanMove = false;
            break;
        }
    }

    // Check if both can move simultaneously
    if (snukeCanMove && fnukeCanMove) {
        return true;
    }

    // Check if Snuke can move from A to C and Fnuke can move from B to D with intermediate steps
    for (int i = A + 1; i <= C; ++i) {
        if (S[i - 1] == '#' || i == B) continue;
        for (int j = B + 1; j <= D; ++j) {
            if (S[j - 1] == '#' || j == A || j == i) continue;
            return true;
        }
    }

    return false;
}

int main() {
    int N, A, B, C, D;
    string S;
    cin >> N >> A >> B >> C >> D >> S;

    if (canMove(N, A, B, C, D, S)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
