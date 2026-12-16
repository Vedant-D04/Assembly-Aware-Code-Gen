#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll h,w,n;
    cin >> h >> w >> n;
    vector<pair<ll,ll>> points(n);
    for(int i=0;i<n;i++) cin >> points[i].first >> points[i].second;
    sort(points.begin(),points.end());
    vector<ll> res(10);
    if(n == 0){
        for(int j=0;j<=9;j++){
            if(j == 0) res[j] = (h-2)*(w-2);
            else res[j] = 0;
        }
        for(auto &x:res) cout << x << "\n";
        return 0;
    }
    set<ll> s;
    for(int i=0;i<n;i++){
        s.insert(points[i].first);
        s.insert(points[i].second);
    }
    vector<ll> rowvec(s.begin(),s.end()),colvec(s.begin(),s.end());
    rowvec.push_back(h+1),colvec.push_back(w+1);
    s.clear();
    for(int i=0;i<rowvec.size()-1;i++){
        s.insert(rowvec[i+1]-rowvec[i]);
    }
    for(int i=0;i<colvec.size()-1;i++){
        s.insert(colvec[i+1]-colvec[i]);
    }
    vector<ll> vec(s.begin(),s.end());
    sort(vec.rbegin(),vec.rend());
    for(int i=0;i<vec.size();i++){
        if(i > 9) break;
        ll x = vec[i];
        ll num = 0;
        for(int j=0;j<n;j++){
            if(points[j].first+x <= h && points[j].second+x <= w){
                num++;
            }
        }
        res[num]++;
    }
    ll total = (h-2)*(w-2);
    for(int i=1;i<=9;i++){
        res[i] = (res[i-1]+res[i]) % MOD;
    }
    for(int i=0;i<=9;i++){
        res[i] = (total - res[i] + MOD) % MOD;
    }
    for(auto &x:res) cout << x << "\n";
}
