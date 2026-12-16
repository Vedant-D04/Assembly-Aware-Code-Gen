#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll add(ll a, ll b, ll mod) {
    return (a + b >= mod ? a + b - mod : a + b);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll H,W,N;
    cin >> H >> W >> N;
    vector<ll> A(N);
    vector<ll> B(N);
    for(int i=0;i<N;++i){
        cin >> A[i] >> B[i];
    }
    sort(A.begin(),A.end());
    sort(B.begin(),B.end());
    vector<ll> D(N);
    for(int i=0;i<N;++i){
        D[i] = i==0?1:A[i]-A[i-1];
    }
    for(int i=N-1;i>=1;--i){
        D[i] += D[i-1];
    }
    vector<ll> E(N);
    for(int i=0;i<N;++i){
        E[i] = i==0?1:B[i]-B[i-1];
    }
    for(int i=N-1;i>=1;--i){
        E[i] += E[i-1];
    }
    vector<ll> F(10,0);
    if(N==0){
        F[0] = (H-2)*(W-2);
    }else{
        for(int i=0;i<N;++i){
            ll x = A[i]-1;
            ll y = B[i]-1;
            if(x>=2 && y>=2){
                F[0] = add(F[0], (x-1)*(y-1), (H-2)*(W-2));
            }
            if(x>=2 && y<=W-3){
                F[0] = add(F[0], (x-1)*(W-y-2), (H-2)*(W-2));
            }
            if(x<=H-3 && y>=2){
                F[0] = add(F[0], (H-x-2)*(y-1), (H-2)*(W-2));
            }
            if(x<=H-3 && y<=W-3){
                F[0] = add(F[0], (H-x-2)*(W-y-2), (H-2)*(W-2));
            }
            if(x>=2){
                F[1] = add(F[1], (x-1)*E[i], (H-2)*(W-2));
            }
            if(y>=2){
                F[1] = add(F[1], (y-1)*D[i], (H-2)*(W-2));
            }
            if(x>=2 && y<=W-3){
                F[1] = add(F[1], (x-1)*(W-y-2), (H-2)*(W-2));
            }
            if(x<=H-3 && y>=2){
                F[1] = add(F[1], (H-x-2)*(y-1), (H-2)*(W-2));
            }
            if(i<N-1){
                F[2] = add(F[2], E[i]*D[i], (H-2)*(W-2));
                F[2] = add(F[2], E[i]*(N-i-1), (H-2)*(W-2));
                F[2] = add(F[2], D[i]*(N-i-1), (H-2)*(W-2));
                F[2] = add(F[2], (N-i-1)*(N-i-2)/2, (H-2)*(W-2));
            }
            F[3] = add(F[3], E[i], (H-2)*(W-2));
            F[3] = add(F[3], D[i], (H-2)*(W-2));
            F[3] = add(F[3], (N-i-1), (H-2)*(W-2));
            F[4] = add(F[4], 1, (H-2)*(W-2));
        }
    }
    for(int i=1;i<=9;++i){
        F[i] = add(F[i], F[i-1], (H-2)*(W-2));
    }
    for(int i=0;i<10;++i){
        cout << F[i] << "\n";
    }
}
