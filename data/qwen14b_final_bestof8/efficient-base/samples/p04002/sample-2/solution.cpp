#include <iostream>
#include <vector>
using namespace std;

typedef long long ll;

const int MAXN = 100005;
const int MAXM = 10;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll H, W, N;
    cin >> H >> W >> N;

    vector<pair<ll, ll>> painted(N);
    for(int i = 0; i < N; ++i){
        cin >> painted[i].first >> painted[i].second;
    }

    sort(painted.begin(), painted.end());

    ll result[10] = {0};
    ll total_subrectangles = (H - 2) * (W - 2);

    for(ll i = 0; i <= H - 3; ++i){
        ll black_count = 0;
        for(ll j = 0; j < N && painted[j].first == i + 1; ++j){
            ++black_count;
        }

        ll j = 0;
        for(ll k = 0; k <= W - 3; ++k){
            while(j < N && painted[j].first == i + 1 && painted[j].second <= k + 3){
                if(painted[j].second >= k + 1){
                    ++black_count;
                }
                ++j;
            }

            while(j < N && painted[j].first == i + 1 && painted[j].second > k + 3){
                if(painted[j].second <= k + 3){
                    --black_count;
                }
                ++j;
            }

            if(black_count >= 0 && black_count <= 9){
                ++result[black_count];
            }
        }
    }

    for(int i = 0; i < 10; ++i){
        cout << result[i] << '\n';
    }

    return 0;
}
