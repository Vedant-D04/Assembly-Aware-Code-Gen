#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> A(N), B(N), C(N);
    for(int &x : A) cin >> x;
    for(int &x : B) cin >> x;
    for(int &x : C) cin >> x;

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    long long ans = 0;
    for(int i = 0; i < N; ++i){
        int j = upper_bound(B.begin(), B.end(), A[i]) - B.begin();
        int k = upper_bound(C.begin(), C.end(), B[j]) - C.begin();
        ans += 1LL * (N - j) * (N - k);
    }

    cout << ans << '\n';
}
