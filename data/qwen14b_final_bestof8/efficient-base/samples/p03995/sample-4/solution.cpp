#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C;
    cin >> R >> C;
    int N;
    cin >> N;

    // Arrays to store the values and their positions
    vector<ll> A(N);
    vector<int> r(N), c(N);
    for(int i = 0; i < N; ++i){
        cin >> r[i] >> c[i] >> A[i];
    }

    // Arrays to store the differences
    vector<ll> dr(R+1), dc(C+1);

    for(int i = 0; i < N; ++i){
        int ri = r[i], ci = c[i];
        ll ai = A[i];
        dr[ri] += ai;
        dc[ci] -= ai;
    }

    // Check if the differences can be balanced
    bool possible = true;
    for(int i = 1; i <= R; ++i){
        for(int j = 1; j <= C; ++j){
            ll expected = dr[i] + dc[j];
            if(expected < 0){
                possible = false;
                break;
            }
        }
        if(!possible) break;
    }

    cout << (possible ? "Yes" : "No") << '\n';
}
