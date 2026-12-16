#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string input;
    while (cin >> input && input != "#") {
        int n = input.size();
        int violations = 0;
        
        // Mapping of directions to their positions on the platform
        int dirMap[10] = { -1, 0, 1, 2, 3, -1, 4, 5, 6, 7 };
        
        // Initial positions of the feet
        int leftFoot = -1, rightFoot = -1;
        bool turn = true; // Start with left foot
        
        for (int i = 0; i < n; ++i) {
            int dir = dirMap[input[i] - '0'];
            
            if (turn) {
                // Left foot's turn
                if (dir == rightFoot) {
                    ++violations;
                }
                leftFoot = dir;
            } else {
                // Right foot's turn
                if (dir == leftFoot) {
                    ++violations;
                }
                rightFoot = dir;
            }
            
            turn = !turn; // Switch turns
        }
        
        cout << violations << '\n';
    }
    
    return 0;
}
