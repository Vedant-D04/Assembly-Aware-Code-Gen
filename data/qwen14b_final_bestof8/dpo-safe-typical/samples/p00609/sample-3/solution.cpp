#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

#define EPS (1e-10)
#define EQ(a,b) (abs((a)-(b))<EPS)

int main(){
    int an, bn, r;
    int flyX[100001];
    int flyY[100001];
    vector<pair<int, int>> energy[10001];
    int sum;
    while(cin >> an >> bn >> r && !(an == 0 && bn == 0 && r == 0)){
        for(int i = 0; i < 10001; i++) energy[i].clear();
        for(int i = 0; i < an; i++) cin >> flyX[i] >> flyY[i];
        int minX = 10000000, maxX = -1;
        for(int i = 0; i < bn; i++){
            int px, py;
            cin >> px >> py;
            energy[px].emplace_back(py, py);
        }
        for(int i = 0; i < 10001; i++) sort(energy[i].begin(), energy[i].end());
        sum = 0;
        for(int i = 0; i < an; i++){
            int minX = max(0, flyX[i] - 4 * r);
            int maxX = min(9999, flyX[i] + 4 * r);
            for(int j = minX; j <= maxX; j++){
                if(energy[j].empty()) continue;
                double rad = 16 * r * r;
                double dx = flyX[i] - j;
                dx *= dx;
                if(dx > rad) continue;
                double dy = sqrt(rad - dx);
                int minY = flyY[i] - (int)dy + (dy - (int)dy > EPS ? 1 : 0);
                int maxY = flyY[i] + (int)dy;
                auto it = lower_bound(energy[j].begin(), energy[j].end(), make_pair(minY, minY));
                auto jt = upper_bound(it, energy[j].end(), make_pair(maxY, maxY));
                sum += jt - it;
            }
        }
        cout << sum << '\n';
    }

    return 0;
}
