#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 100010;
const int MAXJ = 10;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll H, W, N;
    cin >> H >> W >> N;

    vector<pair<ll, ll>> paints(N);
    for(int i = 0; i < N; ++i){
        cin >> paints[i].first >> paints[i].second;
        --paints[i].first;
        --paints[i].second;
    }

    vector<int> counts(MAXJ, 0);

    // Calculate the number of 3x3 subrectangles containing exactly j black cells
    for(int i = 0; i <= H - 3; ++i){
        for(int j = 0; j <= W - 3; ++j){
            int black_count = 0;
            for(int x = i; x < i + 3; ++x){
                for(int y = j; y < j + 3; ++y){
                    if(binary_search(paints.begin(), paints.end(), make_pair(x, y))){
                        ++black_count;
                    }
                }
            }
            ++counts[black_count];
        }
    }

    for(int j = 0; j < MAXJ; ++j){
        cout << counts[j] << "\n";
    }

    return 0;
}
