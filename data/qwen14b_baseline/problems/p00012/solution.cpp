#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

// Function to calculate the area of a triangle given its vertices
double triangleArea(double x1, double y1, double x2, double y2, double x3, double y3) {
    return abs((x1*(y2-y3) + x2*(y3-y1) + x3*(y1-y2)) / 2.0);
}

// Function to check if point P is inside the triangle formed by A, B, C
bool isPointInTriangle(double x1, double y1, double x2, double y2, double x3, double y3, double xp, double yp) {
    double A = triangleArea(x1, y1, x2, y2, x3, y3);
    double A1 = triangleArea(xp, yp, x2, y2, x3, y3);
    double A2 = triangleArea(x1, y1, xp, yp, x3, y3);
    double A3 = triangleArea(x1, y1, x2, y2, xp, yp);
    
    // Check if the sum of the areas of the sub-triangles is equal to the area of the main triangle
    return (abs(A - (A1 + A2 + A3)) < 1e-9);
}

int main() {
    double x1, y1, x2, y2, x3, y3, xp, yp;
    
    while (cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> xp >> yp) {
        if (isPointInTriangle(x1, y1, x2, y2, x3, y3, xp, yp)) {
            cout << "YES" << endl;
        } else {
            cout << "NO" << endl;
        }
    }
    
    return 0;
}
