#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 100005;
const int MAXJ = 10;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll H, W, N;
    cin >> H >> W >> N;

    vector<pair<ll, ll>> painted(N);
    for(int i = 0; i < N; ++i){
        cin >> painted[i].first >> painted[i].second;
    }

    // Sort the painted cells by row, then by column
    sort(painted.begin(), painted.end());

    // Count the number of 3x3 subrectangles with exactly j black cells
    ll count[MAXJ] = {0};

    // Iterate over all possible top-left corners of 3x3 subrectangles
    for(ll r = 1; r <= H - 2; ++r){
        for(ll c = 1; c <= W - 2; ++c){
            // Count the number of black cells in this 3x3 subrectangle
            int blackCount = 0;
            for(int i = 0; i < N && painted[i].first <= r + 2; ++i){
                if(painted[i].first >= r && painted[i].second >= c && painted[i].second <= c + 2){
                    ++blackCount;
                }
            }
            if(blackCount >= 0 && blackCount <= 9){
                ++count[blackCount];
            }
        }
    }

    // Output the results
    for(int j = 0; j < MAXJ; ++j){
        cout << count[j] << '\n';
    }

    return 0;
}
