#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <cmath>
#include <immintrin.h>

#define EPS (1e-10)
#define EQ(a,b) (fabs((a)-(b))<EPS)

using namespace std;

inline float rsqrtf(float x) {
    __m128 x1 = _mm_set_ss(x);
    __m128 r1 = _mm_rsqrt_ss(x1);
    float r = _mm_cvtss_f32(r1);
    return r;
}

int main(){
    int an, bn, r;
    int flyX[100001];
    int flyY[100001];
    vector<pair<int, int>> energy[10001];
    int sum;
    while(cin >> an >> bn >> r && !(an == 0 && bn == 0 && r == 0)){
        for(int i = 0; i < 10001; i++){
            energy[i].clear();
        }
        for(int i = 0; i < an; i++){
            cin >> flyX[i] >> flyY[i];
        }
        for(int i = 0; i < bn; i++){
            int px, py;
            cin >> px >> py;
            energy[px].emplace_back(py, 1);
        }
        for(int i = 0; i < 10001; i++){
            sort(energy[i].begin(), energy[i].end());
        }
        sum = 0;
        for(int i = 0; i < an; i++){
            int minx = max(0, flyX[i] - 4 * r);
            int maxx = min(9999, flyX[i] + 4 * r);
            for(int j = minx; j <= maxx; j++){
                if(energy[j].empty()){
                    continue;
                }
                int dx = flyX[i] - j;
                float ddx = dx * dx;
                float limit = 16 * r * r - ddx;
                if(limit <= 0){
                    continue;
                }
                float sqrt_limit = rsqrtf(limit);
                int lolimit = flyY[i] - (int)(sqrt_limit * r + EPS);
                int ovlimit = flyY[i] + (int)(sqrt_limit * r + EPS);
                auto lower = lower_bound(energy[j].begin(), energy[j].end(), make_pair(lolimit, 0));
                auto upper = upper_bound(lower, energy[j].end(), make_pair(ovlimit, 0));
                sum += distance(lower, upper);
            }
        }
        cout << sum << '\n';
    }
    return 0;
}
