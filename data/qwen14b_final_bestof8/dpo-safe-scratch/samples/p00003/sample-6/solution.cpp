#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool isRightTriangle(int a, int b, int c) {
    // Sort the sides to ensure that c is the longest side
    vector<int> sides = {a, b, c};
    sort(sides.begin(), sides.end());
    
    // Check the Pythagorean theorem: a^2 + b^2 = c^2
    return (sides[0] * sides[0] + sides[1] * sides[1]) == (sides[2] * sides[2]);
}

int main() {
    int N;
    cin >> N;
    
    while (N--) {
        int a, b, c;
        cin >> a >> b >> c;
        
        if (isRightTriangle(a, b, c)) {
            cout << "YES" << endl;
        } else {
            cout << "NO" << endl;
        }
    }
    
    return 0;
}
