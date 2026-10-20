#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Cake {
    ll beauty, tastiness, popularity;
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    vector<Cake> cakes(N);
    for(int i=0;i<N;i++){
        cin >> cakes[i].beauty >> cakes[i].tastiness >> cakes[i].popularity;
    }
    
    // Generate all possible subsets of size M
    vector<ll> dp(1 << N, 0);
    for(int mask = 0; mask < (1 << N); mask++){
        if(__builtin_popcount(mask) == M){
            ll total_beauty = 0, total_tastiness = 0, total_popularity = 0;
            for(int i=0;i<N;i++){
                if(mask & (1 << i)){
                    total_beauty += cakes[i].beauty;
                    total_tastiness += cakes[i].tastiness;
                    total_popularity += cakes[i].popularity;
                }
            }
            dp[mask] = abs(total_beauty) + abs(total_tastiness) + abs(total_popularity);
        }
    }
    
    cout << *max_element(dp.begin(), dp.end()) << "\n";
    
    return 0;
}
