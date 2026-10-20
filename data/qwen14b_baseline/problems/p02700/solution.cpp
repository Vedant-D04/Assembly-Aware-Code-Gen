#include <iostream>
using namespace std;

int main() {
    int A, B, C, D;
    cin >> A >> B >> C >> D;

    // Calculate the number of turns each monster can survive
    int takahashi_turns = (C + B - 1) / B; // Ceiling division
    int aoki_turns = (A + D - 1) / D;     // Ceiling division

    // Determine the winner
    if (takahashi_turns > aoki_turns) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
