#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    int x, y;
    cin >> s >> x >> y;

    // Directions: 0 - right, 1 - up, 2 - left, 3 - down
    int dir = 0;
    int cx = 0, cy = 0;

    for (char c : s) {
        if (c == 'F') {
            if (dir == 0) cx++;
            else if (dir == 1) cy++;
            else if (dir == 2) cx--;
            else if (dir == 3) cy--;
        } else if (c == 'T') {
            dir = (dir + 1) % 4; // Turn 90 degrees clockwise
        }
    }

    if (cx == x && cy == y) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
