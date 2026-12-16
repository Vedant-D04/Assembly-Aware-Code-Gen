#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    
    vector<int> A(N), B(N), C(N);
    for (int &a : A) cin >> a;
    for (int &b : B) cin >> b;
    for (int &c : C) cin >> c;
    
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());
    
    long long ans = 0;
    int j = 0, k = 0;
    
    for (int i = 0; i < N; ++i) {
        while (j < N && B[j] <= A[i]) j++;
        while (k < N && C[k] <= B[j]) k++;
        
        if (j < N && k < N)
            ans += (N - k);
    }
    
    cout << ans;
    
    return 0;
}
