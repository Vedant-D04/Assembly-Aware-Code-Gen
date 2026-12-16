#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long C, K;
    cin >> N >> C >> K;

    vector<long long> T(N);
    for(auto &t : T) cin >> t;
    sort(T.begin(), T.end());

    long long ans = 0;
    for(int i = 0; i < N; ++i){
        long long start = T[i];
        int j = i;
        while(j < N && T[j] - start <= K){
            if(j - i + 1 == C){
                break;
            }
            ++j;
        }
        ans += (j - i + C - 1) / C;
        i = j - 1;
    }

    cout << ans << '\n';
}
