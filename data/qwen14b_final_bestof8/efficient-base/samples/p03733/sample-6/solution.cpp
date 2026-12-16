#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll T;
    cin >> N >> T;

    vector<ll> times(N);
    for(int i=0; i<N; ++i){
        cin >> times[i];
    }

    ll total_time = 0;
    ll current_end = 0;

    for(int i=0; i<N; ++i){
        if(times[i] >= current_end){
            total_time += T;
            current_end = times[i] + T;
        } else {
            ll overlap = min(T, current_end - times[i]);
            total_time += T - overlap;
            current_end += T - overlap;
        }
    }

    cout << total_time << '\n';
    return 0;
}
