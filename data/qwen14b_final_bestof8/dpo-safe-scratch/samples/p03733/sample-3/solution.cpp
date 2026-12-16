#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    long long T;
    cin >> N >> T;
    vector<long long> times(N);
    for(auto &x: times) cin >> x;
    long long ans = 0;
    long long start = 0;
    for(int i=0; i<N; ++i){
        if(times[i] >= start){
            ans += T;
            start = times[i] + T;
        }
        else{
            if(times[i] + T > start){
                ans += times[i] + T - start;
                start = times[i] + T;
            }
        }
    }
    cout << ans;
}
