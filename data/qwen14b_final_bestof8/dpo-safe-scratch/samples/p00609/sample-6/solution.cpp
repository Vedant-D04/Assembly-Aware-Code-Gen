#include <bits/stdc++.h>
using namespace std;

// Function to calculate squared distance between two points
long long squaredDistance(int x1, int y1, int x2, int y2) {
    return 1LL * (x1 - x2) * (x1 - x2) + 1LL * (y1 - y2) * (y1 - y2);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    while(true){
        int AN, BN, R;
        cin >> AN >> BN >> R;
        
        if(AN == 0 && BN == 0) break;
        
        vector<pair<int, int>> planes(AN);
        vector<pair<int, int>> bullets(BN);
        
        // Reading the coordinates of the planes
        for(auto &p : planes) cin >> p.first >> p.second;
        
        // Reading the coordinates of the bullets
        for(auto &b : bullets) cin >> b.first >> b.second;
        
        // Sorting the bullets based on their x-coordinates
        sort(bullets.begin(), bullets.end());
        
        long long totalPower = 0;
        
        // Calculating the fighting power for each plane
        for(const auto &[px, py] : planes){
            int count = 0;
            
            // Using binary search to find the range of bullets within 2R distance in x-direction
            int left = lower_bound(bullets.begin(), bullets.end(), make_pair(px - 2 * R, INT_MIN)) - bullets.begin();
            int right = upper_bound(bullets.begin(), bullets.end(), make_pair(px + 2 * R, INT_MAX)) - bullets.begin();
            
            for(int i = left; i < right; ++i){
                const auto &[bx, by] = bullets[i];
                if(squaredDistance(px, py, bx, by) <= 4 * R * R){
                    count++;
                }
            }
            
            totalPower += count;
        }
        
        cout << totalPower << '\n';
    }
}
