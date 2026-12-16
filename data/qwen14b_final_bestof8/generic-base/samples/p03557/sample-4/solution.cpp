#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    
    vector<int> A(N), B(N), C(N);
    for(int& x : A) cin >> x;
    for(int& x : B) cin >> x;
    for(int& x : C) cin >> x;
    
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());
    
    long long ans = 0;
    int i = 0, j = 0, k = 0;
    
    for(int b : B){
        while(i < N && A[i] >= b) ++i;
        while(j < N && C[j] <= b) ++j;
        ans += (long long)(N-i) * (j-k);
        if(j == N) break;
    }
    
    cout << ans;
}
