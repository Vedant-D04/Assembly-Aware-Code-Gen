#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAXN = 1e5 + 5;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll H, W, N;
    cin >> H >> W >> N;
    vector<pair<ll, ll>> paint(N);
    for(int i = 0; i < N; ++i){
        cin >> paint[i].first >> paint[i].second;
    }
    sort(paint.begin(), paint.end());
    vector<ll> cnt(10, 0);
    for(ll h = 0; h <= H - 3; ++h){
        for(ll w = 0; w <= W - 3; ++w){
            int c = 0;
            for(int i = 0; i < N; ++i){
                if(paint[i].first >= h + 3 || paint[i].first < h) continue;
                if(paint[i].second >= w + 3 || paint[i].second < w) continue;
                ++c;
            }
            ++cnt[c];
        }
    }
    for(int i = 0; i < 10; ++i){
        cout << cnt[i] << '\n';
    }
}
