#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    for(auto &v:a) cin >> v;
    for(auto &v:b) cin >> v;
    
    long long sum_a = accumulate(a.begin(),a.end(),0LL);
    long long sum_b = accumulate(b.begin(),b.end(),0LL);
    if(sum_a<sum_b){
        cout << "-1\n";
        return 0;
    }

    vector<pair<long long,int>> diff(n);
    for(int i=0;i<n;i++){
        diff[i] = {a[i]-b[i],i};
    }
    sort(diff.rbegin(),diff.rend());
    //for(auto [d,i]:diff) cout << d << " " << i << "\n";

    int ans = 0;
    for(auto [d,i]:diff){
        if(d>0){
            long long need = sum_b - sum_a + d;
            if(need<=0){
                ans++;
                sum_a -= d;
            } else {
                if(need<=b[i]){
                    ans++;
                    sum_a -= d;
                } else {
                    cout << "-1\n";
                    return 0;
                }
            }
        }
    }
    cout << ans << "\n";
}
