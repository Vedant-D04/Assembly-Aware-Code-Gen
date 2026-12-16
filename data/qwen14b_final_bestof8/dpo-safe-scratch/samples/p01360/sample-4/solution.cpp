#include <bits/stdc++.h>
using namespace std;

int main(){
    string s;
    while(cin >> s){
        if(s == "#") break;
        int n = s.size();
        vector<int> dp(n+1, n); // dp[i] represents the minimum violations up to the i-th step
        dp[0] = 0;
        
        int lastLeft = -1, lastRight = -1;
        for(int i=0; i<n; i++){
            int dir = s[i] - '1';
            if(dir == 5) continue; // Skip the center (5)
            
            // Calculate possible positions for left and right feet
            vector<pair<int, int>> moves = {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, {6, 7}, {7, 0}};
            int currLeft = (lastLeft == -1) ? 0 : moves[lastLeft].first;
            int currRight = (lastRight == -1) ? 0 : moves[lastRight].second;
            
            // Update dp values
            for(int j=0; j<8; j++){
                if(j == dir) continue;
                if(moves[j].first == currLeft && moves[j].second != currRight)
                    dp[i+1] = min(dp[i+1], dp[i] + (j != lastLeft));
                if(moves[j].second == currRight && moves[j].first != currLeft)
                    dp[i+1] = min(dp[i+1], dp[i] + (j != lastRight));
            }
            
            // Update last positions
            if(moves[dir].first == currLeft)
                lastLeft = dir;
            else
                lastRight = dir;
        }
        
        cout << dp[n] << "\n";
    }
}
