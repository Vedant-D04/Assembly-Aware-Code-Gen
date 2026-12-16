#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long N, M;
    cin >> N >> M;
    vector<long long> A(N);
    for(auto &x : A) cin >> x;

    vector<long long> prefix_sum(N+1, 0);
    for(long long i = 0; i < N; ++i){
        prefix_sum[i+1] = (prefix_sum[i] + A[i]) % M;
    }

    unordered_map<long long, long long> count;
    count[0] = 1;
    long long result = 0;

    for(long long i = 1; i <= N; ++i){
        if(count.find(prefix_sum[i]) != count.end()){
            result += count[prefix_sum[i]];
        }
        count[prefix_sum[i]]++;
    }

    cout << result << '\n';
}
