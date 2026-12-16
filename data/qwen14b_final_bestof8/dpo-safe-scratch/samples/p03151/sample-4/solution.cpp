#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<ll> A(n), B(n);
    for(auto &x: A) cin >> x;
    for(auto &x: B) cin >> x;
    
    ll sumA = accumulate(A.begin(), A.end(), 0LL);
    ll sumB = accumulate(B.begin(), B.end(), 0LL);
    
    if(sumA < sumB){
        cout << "-1\n";
        return 0;
    }
    
    vector<ll> diff;
    for(int i=0;i<n;i++){
        if(A[i] > B[i]){
            diff.push_back(A[i] - B[i]);
        }
    }
    
    sort(diff.rbegin(), diff.rend());
    
    ll need = sumA - sumB;
    int ans = 0;
    
    for(int i=0;i<diff.size();i++){
        need -= diff[i];
        ans++;
        if(need <= 0){
            break;
        }
    }
    
    if(need > 0){
        cout << "-1\n";
    }else{
        cout << ans << "\n";
    }
    
    return 0;
}
