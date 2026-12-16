#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    while (N--) {
        vector<int> sides(3);
        cin >> sides[0] >> sides[1] >> sides[2];
        
        // Sort the sides to make sure the largest side is last
        sort(sides.begin(), sides.end());
        
        // Check the Pythagorean theorem: a^2 + b^2 = c^2
        if (sides[0] * sides[0] + sides[1] * sides[1] == sides[2] * sides[2]) {
            cout << "YES" << endl;
        } else {
            cout << "NO" << endl;
        }
    }
    
    return 0;
}
