#include<bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<int> A(n), B(n), C(n);
    for(int i = 0; i < n; ++i) cin >> A[i];
    for(int i = 0; i < n; ++i) cin >> B[i];
    for(int i = 0; i < n; ++i) cin >> C[i];

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    long long ret = 0;
    for(int i = 0; i < n; ++i){
        int a_cnt = lower_bound(A.begin(), A.end(), B[i]) - A.begin();
        int b_cnt = C.end() - upper_bound(C.begin(), C.end(), B[i]);
        ret += (long long)a_cnt * b_cnt;
    }

    cout << ret << '\n';
    return 0;
}
