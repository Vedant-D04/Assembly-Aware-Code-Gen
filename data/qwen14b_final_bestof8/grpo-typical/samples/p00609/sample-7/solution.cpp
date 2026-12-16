#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

#define EPS (1e-10)

int main() {
    int an, bn, r;
    int flyX[100001];
    int flyY[100001];
    vector<pair<int, int>> energyBullets;
    int sum;
    
    while(cin >> an >> bn >> r && !(an == 0 && bn == 0 && r == 0)) {
        energyBullets.clear();
        
        for(int i = 0; i < an; ++i) {
            cin >> flyX[i] >> flyY[i];
        }
        
        for(int i = 0; i < bn; ++i) {
            int px, py;
            cin >> px >> py;
            energyBullets.emplace_back(px, py);
        }
        
        sort(energyBullets.begin(), energyBullets.end());
        
        sum = 0;
        for(int i = 0; i < an; ++i) {
            int minX = max(0, flyX[i] - 4 * r);
            int maxX = min(9999, flyX[i] + 4 * r);
            
            for(int j = minX; j <= maxX; ++j) {
                int idx = lower_bound(energyBullets.begin(), energyBullets.end(), make_pair(j, INT_MIN)) - energyBullets.begin();
                int endIdx = upper_bound(energyBullets.begin(), energyBullets.end(), make_pair(j, INT_MAX)) - energyBullets.begin();
                
                int limit1 = flyY[i] - (int)sqrt(16 * r * r - (flyX[i] - j) * (flyX[i] - j));
                int limit2 = flyY[i] + (int)sqrt(16 * r * r - (flyX[i] - j) * (flyX[i] - j));
                
                while(idx < endIdx && energyBullets[idx].second < limit1) ++idx;
                while(idx < endIdx && energyBullets[idx].second <= limit2) {
                    ++sum;
                    ++idx;
                }
            }
        }
        
        cout << sum << '\n';
    }
    
    return 0;
}
