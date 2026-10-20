#include <iostream>
using namespace std;

int main() {
    int a, b, c, d;
    cin >> a >> b >> c >> d;

    // Check if A and C can communicate directly
    if (abs(a - c) <= d) {
        cout << "Yes" << endl;
    } 
    // Check if A and C can communicate indirectly through B
    else if (abs(a - b) <= d && abs(b - c) <= d) {
        cout << "Yes" << endl;
    } 
    else {
        cout << "No" << endl;
    }

    return 0;
}
