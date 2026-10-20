#include <iostream>
using namespace std;

bool canRearrange(int r, int c) {
    // If the classroom has only one seat, rearrangement is not possible
    if (r == 1 && c == 1) return false;
    // For any other configuration, rearrangement is possible
    return true;
}

int main() {
    int r, c;
    while (cin >> r >> c) {
        if (r == 0 && c == 0) break;
        if (canRearrange(r, c)) {
            cout << "yes" << endl;
        } else {
            cout << "no" << endl;
        }
    }
    return 0;
}
