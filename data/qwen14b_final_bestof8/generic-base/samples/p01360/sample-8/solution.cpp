#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    while (cin >> s && s != "#") {
        int n = s.size();
        if (n == 0) continue;
        
        int left = 0, right = 0;
        int violations = 0;
        
        for (int i = 0; i < n; ++i) {
            int dir = s[i] - '0';
            bool canLeft = true, canRight = true;
            
            if (i > 0) {
                int prevDir = s[i-1] - '0';
                if ((dir == 1 || dir == 7 || dir == 4 || dir == 8) && (prevDir == 1 || prevDir == 7 || prevDir == 4 || prevDir == 8)) canLeft = false;
                if ((dir == 3 || dir == 9 || dir == 6 || dir == 2) && (prevDir == 3 || prevDir == 9 || prevDir == 6 || prevDir == 2)) canRight = false;
            }
            
            if (left == 0 && canLeft) {
                left = 1;
            } else if (right == 0 && canRight) {
                right = 1;
            } else if (left == 0 && canRight) {
                right = 1;
                ++violations;
            } else if (right == 0 && canLeft) {
                left = 1;
                ++violations;
            } else {
                ++violations;
            }
            
            if (left == 1 && !canLeft) left = 0;
            if (right == 1 && !canRight) right = 0;
        }
        
        cout << violations << "\n";
    }
    return 0;
}
