#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string input;
    while (getline(cin, input)) {
        if (input == "#") break;
        
        int n = input.size();
        vector<int> directions(n);
        for (int i = 0; i < n; ++i) {
            directions[i] = input[i] - '0';
        }
        
        int violations = 0;
        int prev_direction = 0;
        bool use_left_foot = true;
        
        for (int i = 0; i < n; ++i) {
            int current_direction = directions[i];
            
            if (current_direction == prev_direction) {
                violations++;
            } else {
                // Check if the move is valid based on the foot position
                if (use_left_foot) {
                    if (current_direction == 1 || current_direction == 7 || current_direction == 3) {
                        use_left_foot = !use_left_foot;
                    }
                } else {
                    if (current_direction == 9 || current_direction == 3 || current_direction == 1) {
                        use_left_foot = !use_left_foot;
                    }
                }
            }
            
            prev_direction = current_direction;
        }
        
        cout << violations << endl;
    }
    
    return 0;
}
