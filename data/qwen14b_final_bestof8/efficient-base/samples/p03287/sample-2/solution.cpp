#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll M;
    cin >> N >> M;
    vector<ll> A(N);
    for(int i = 0; i < N; ++i){
        cin >> A[i];
    }

    vector<ll> prefix_sum(N + 1);
    for(int i = 0; i < N; ++i){
        prefix_sum[i + 1] = (prefix_sum[i] + A[i]) % M;
    }

    map<ll, int> count_map;
    count_map[0] = 1;
    ll result = 0;
    for(int i = 1; i <= N; ++i){
        if(count_map.find(prefix_sum[i]) != count_map.end()){
            result += count_map[prefix_sum[i]];
        }
        count_map[prefix_sum[i]]++;
    }

    cout << result << '\n';
}
