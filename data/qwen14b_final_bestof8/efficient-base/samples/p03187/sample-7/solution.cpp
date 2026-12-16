#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll L, N;
    cin >> L >> N;
    
    vector<ll> X(N);
    for(auto &x : X) cin >> x;
    
    sort(X.begin(), X.end());
    
    ll max_dist = 0;
    ll last_burnt = 0;
    ll dir = 1; // 1 for counter-clockwise, -1 for clockwise
    
    for(int i = 0; i < N; ++i){
        ll dist;
        if(dir == 1){
            dist = (X[i] - last_burnt + L) % L;
        } else {
            dist = (last_burnt - X[i] + L) % L;
        }
        max_dist += dist;
        last_burnt = X[i];
        dir *= -1;
    }
    
    // Check the final segment from the last burnt tree back to the starting point
    if(dir == -1){
        max_dist += (L - last_burnt);
    } else {
        max_dist += last_burnt;
    }
    
    cout << max_dist << "\n";
}
