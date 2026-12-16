#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string input;
    while (cin >> input && input != "#") {
        int n = input.size();
        vector<int> dp(n, 0);
        
        if (n == 0) {
            cout << 0 << endl;
            continue;
        }
        
        // Initialize the first step
        dp[0] = 0;
        
        for (int i = 1; i < n; ++i) {
            // Check if the current arrow is adjacent to the previous one
            bool is_adjacent = false;
            int prev = input[i-1] - '0';
            int curr = input[i] - '0';
            
            // Define adjacency based on the given grid layout
            if ((prev == 1 && curr == 2) || (prev == 2 && curr == 1) ||
                (prev == 2 && curr == 3) || (prev == 3 && curr == 2) ||
                (prev == 3 && curr == 4) || (prev == 4 && curr == 3) ||
                (prev == 4 && curr == 5) || (prev == 5 && curr == 4) ||
                (prev == 5 && curr == 6) || (prev == 6 && curr == 5) ||
                (prev == 6 && curr == 7) || (prev == 7 && curr == 6) ||
                (prev == 7 && curr == 8) || (prev == 8 && curr == 7) ||
                (prev == 8 && curr == 1) || (prev == 1 && curr == 8)) {
                is_adjacent = true;
            }
            
            if (is_adjacent) {
                dp[i] = dp[i-1];
            } else {
                dp[i] = dp[i-1] + 1;
            }
        }
        
        cout << dp[n-1] << endl;
    }
    return 0;
}
