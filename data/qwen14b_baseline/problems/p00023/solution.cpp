#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int N;
    cin >> N;
    
    while (N--) {
        double xa, ya, ra, xb, yb, rb;
        cin >> xa >> ya >> ra >> xb >> yb >> rb;
        
        // Calculate the distance between the centers of the circles
        double distance = sqrt((xb - xa) * (xb - xa) + (yb - ya) * (yb - ya));
        
        // Check if one circle is inside the other
        if (distance + rb <= ra) {
            cout << "2" << endl;
        } else if (distance + ra <= rb) {
            cout << "-2" << endl;
        } else if (distance <= ra + rb) {
            cout << "1" << endl;
        } else {
            cout << "0" << endl;
        }
    }
    
    return 0;
}
