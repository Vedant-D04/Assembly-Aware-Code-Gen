#include <iostream>
using namespace std;

int main() {
    int a, b, h;
    cin >> a >> b >> h;
    
    // Calculate the area of the trapezoid
    int area = (a + b) * h / 2;
    
    // Output the area
    cout << area << endl;
    
    return 0;
}
