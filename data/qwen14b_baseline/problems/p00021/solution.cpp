#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main() {
    int n;
    cin >> n;
    
    while (n--) {
        double x1, y1, x2, y2, x3, y3, x4, y4;
        cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4;
        
        // Calculate the slopes of the lines AB and CD
        double slope_AB = (y2 - y1) / (x2 - x1);
        double slope_CD = (y4 - y3) / (x4 - x3);
        
        // Check if the slopes are equal (within a small epsilon to account for floating-point precision)
        if (fabs(slope_AB - slope_CD) < 1e-9) {
            cout << "YES" << endl;
        } else {
            cout << "NO" << endl;
        }
    }
    
    return 0;
}
