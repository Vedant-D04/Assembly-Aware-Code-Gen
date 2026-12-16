#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    string input;
    while (getline(cin, input)) {
        if (input == "#") break;
        
        int n = input.size();
        unordered_map<int, int> dirMap = {{1, 0}, {2, 1}, {3, 2}, {4, 5}, {6, 7}, {7, 6}, {8, 3}, {9, 4}};
        
        int left = -1, right = -1;
        int violations = 0;
        
        for (int i = 0; i < n; ++i) {
            int dir = dirMap[input[i] - '0'];
            if ((left == -1 && right == -1) || (left != -1 && right != -1)) {
                if (left == -1) {
                    left = dir;
                } else {
                    right = dir;
                }
            } else if (left != -1) {
                if (dir == left) {
                    violations++;
                    left = dir;
                } else {
                    right = dir;
                }
            } else {
                if (dir == right) {
                    violations++;
                    right = dir;
                } else {
                    left = dir;
                }
            }
            
            // Ensure left foot is not to the right of right foot
            if (left != -1 && right != -1) {
                int diff = (left - right + 8) % 8;
                if (diff == 1 || diff == 3 || diff == 5 || diff == 7) {
                    swap(left, right);
                    violations++;
                }
            }
        }
        
        cout << violations << endl;
    }
    return 0;
}
