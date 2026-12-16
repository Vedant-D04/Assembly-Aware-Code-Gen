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

    // Prefix sum array
    vector<ll> prefix_sum(N + 1, 0);
    for(int i = 0; i < N; ++i){
        prefix_sum[i + 1] = prefix_sum[i] + A[i];
    }

    // Map to store the frequency of remainders
    map<ll, int> remainder_count;
    remainder_count[0] = 1;

    ll result = 0;
    for(int i = 1; i <= N; ++i){
        ll current_remainder = (prefix_sum[i] % K + K) % K;
        ll target_remainder = (current_remainder - i + K) % K;

        if(remainder_count.find(target_remainder) != remainder_count.end()){
            result += remainder_count[target_remainder];
        }

        remainder_count[current_remainder]++;
    }

    cout << result << '\n';

    return 0;
}
