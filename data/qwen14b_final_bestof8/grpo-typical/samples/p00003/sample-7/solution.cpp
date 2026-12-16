#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int N;
    cin >> N;
    while (N--) {
        int sides[3];
        for (int i = 0; i < 3; ++i) {
            cin >> sides[i];
        }
        
        // Sort the sides to simplify the right triangle check
        sort(sides, sides + 3);
        
        // Check if it forms a right triangle
        if (sides[0] * sides[0] + sides[1] * sides[1] == sides[2] * sides[2]) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
