#include <iostream>
#include <vector>
using namespace std;

int main() {
    int q;
    cin >> q;
    while (q--) {
        int x0, y0, x1, y1, x2, y2, x3, y3;
        cin >> x0 >> y0 >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
        
        // Calculate direction vectors for the lines
        int dx1 = x1 - x0;
        int dy1 = y1 - y0;
        int dx2 = x3 - x2;
        int dy2 = y3 - y2;
        
        // Check if lines are parallel
        if (dx1 * dy2 == dx2 * dy1) {
            cout << "2" << endl;
        }
        // Check if lines are orthogonal
        else if (dx1 * dx2 + dy1 * dy2 == 0) {
            cout << "1" << endl;
        }
        else {
            cout << "0" << endl;
        }
    }
    return 0;
}
