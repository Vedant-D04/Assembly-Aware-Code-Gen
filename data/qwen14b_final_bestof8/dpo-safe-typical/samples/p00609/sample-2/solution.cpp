#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

#define EPS (1e-10)
#define EQ(a,b) (fabs((a)-(b)) < EPS)

using namespace std;

int main() {
    int an, bn, r;
    vector<pair<int, int>> fly;
    vector<pair<int, int>> energy;
    
    while (cin >> an >> bn >> r && !(an == 0 && bn == 0 && r == 0)) {
        fly.clear();
        energy.clear();
        
        fly.resize(an);
        energy.resize(bn);
        
        for (int i = 0; i < an; ++i) {
            cin >> fly[i].first >> fly[i].second;
        }
        
        for (int i = 0; i < bn; ++i) {
            cin >> energy[i].first >> energy[i].second;
        }
        
        sort(fly.begin(), fly.end());
        sort(energy.begin(), energy.end());
        
        int sum = 0;
        
        for (int i = 0; i < an; ++i) {
            int minX = max(0, fly[i].first - 4 * r);
            int maxX = min(9999, fly[i].first + 4 * r);
            
            auto it1 = lower_bound(energy.begin(), energy.end(), make_pair(minX, INT_MIN));
            auto it2 = upper_bound(energy.begin(), energy.end(), make_pair(maxX, INT_MAX));
            
            for (auto it = it1; it != it2; ++it) {
                int dx = abs(fly[i].first - it->first);
                if (dx > 4 * r) continue;
                
                double dy = sqrt(16 * r * r - dx * dx);
                int minY = max((int)ceil(fly[i].second - dy), it->second);
                int maxY = min((int)floor(fly[i].second + dy), (it + 1)->second - 1);
                
                if (minY <= maxY) {
                    sum += maxY - minY + 1;
                }
            }
        }
        
        cout << sum << '\n';
    }

    return 0;
}
