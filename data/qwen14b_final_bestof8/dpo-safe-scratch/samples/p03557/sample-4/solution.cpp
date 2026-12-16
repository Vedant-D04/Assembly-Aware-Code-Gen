#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    
    vector<int> A(N), B(N), C(N);
    for(int &x:A) cin >> x;
    for(int &x:B) cin >> x;
    for(int &x:C) cin >> x;
    
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());
    
    long long ans = 0;
    for(int i=0;i<N;i++){
        int a = A[i];
        auto it1 = upper_bound(B.begin(), B.end(), a);
        int cnt1 = distance(it1, B.end());
        
        for(int j=i+1;j<N;j++){
            int b = B[j];
            if(b <= a) continue;
            
            auto it2 = upper_bound(C.begin(), C.end(), b);
            int cnt2 = distance(it2, C.end());
            
            ans += (long long)cnt1 * cnt2;
        }
    }
    
    cout << ans;
}
