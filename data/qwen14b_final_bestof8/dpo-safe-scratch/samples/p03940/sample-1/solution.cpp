#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    long long E, T;
    cin >> N >> E >> T;

    vector<long long> x(N);
    for(auto &xi : x) cin >> xi;

    long long max_delay = max(T, E - x.back());

    long long total_time = 0;

    for(int i = 0; i < N; ++i){
        long long time_to_bear = x[i];
        long long time_to_coin = time_to_bear + max_delay;
        total_time += time_to_coin;
    }

    cout << total_time;
}
