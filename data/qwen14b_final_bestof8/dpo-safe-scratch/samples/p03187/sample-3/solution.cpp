#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = 1e18;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll L, N;
    cin >> L >> N;
    vector<ll> X(N);
    for(auto &x:X) cin >> x;
    sort(X.begin(), X.end());
    ll ans = 0;
    vector<ll> visited(N, 0);
    ll curr = 0;
    while(true){
        ll maxdist = -INF;
        ll next = -1;
        ll dir = 0;
        for(int i=0;i<N;i++){
            if(visited[i]) continue;
            ll dist;
            if(X[i] >= curr){
                dist = X[i] - curr;
            } else {
                dist = L - curr + X[i];
            }
            if(dist > maxdist){
                maxdist = dist;
                next = i;
                dir = 1;
            }
        }
        for(int i=N-1;i>=0;i--){
            if(visited[i]) continue;
            ll dist;
            if(curr >= X[i]){
                dist = curr - X[i];
            } else {
                dist = L - X[i] + curr;
            }
            if(dist > maxdist){
                maxdist = dist;
                next = i;
                dir = -1;
            }
        }
        if(next == -1) break;
        ans += maxdist;
        curr = X[next];
        visited[next] = 1;
    }
    cout << ans << "\n";
}
