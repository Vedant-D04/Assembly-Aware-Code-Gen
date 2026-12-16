#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll K;
    cin >> N >> K;

    vector<ll> A(N);
    for(int i = 0; i < N; ++i){
        cin >> A[i];
    }

    vector<ll> prefix_sum(N + 1, 0);
    for(int i = 0; i < N; ++i){
        prefix_sum[i + 1] = (prefix_sum[i] + A[i]) % K;
    }

    map<ll, ll> count_map;
    count_map[0] = 1;
    ll result = 0;

    for(int i = 1; i <= N; ++i){
        ll target = (prefix_sum[i] - i + K) % K;
        if(count_map.find(target) != count_map.end()){
            result += count_map[target];
        }
        count_map[prefix_sum[i]]++;
    }

    cout << result << '\n';

    return 0;
}
