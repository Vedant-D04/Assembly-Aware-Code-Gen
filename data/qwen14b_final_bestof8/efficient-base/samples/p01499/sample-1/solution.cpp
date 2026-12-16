#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1000000007;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, T;
    cin >> N >> T;
    
    vector<int> difficulties(N);
    for(int &d : difficulties){
        cin >> d;
    }

    vector<ll> dp(N, 0);
    dp[0] = 1;
    multiset<int> ms;
    ms.insert(difficulties[0]);

    for(int i = 1; i < N; ++i){
        int current_difficulty = difficulties[i];
        auto it = ms.upper_bound(current_difficulty - T);
        dp[i] = (dp[i] + (it == ms.begin() ? 0 : *prev(it))) % MOD;
        ms.insert(current_difficulty);
        if(ms.size() > T + 1){
            ms.erase(ms.find(difficulties[i - T - 1]));
        }
    }

    cout << dp[N - 1] << '\n';
    return 0;
}
