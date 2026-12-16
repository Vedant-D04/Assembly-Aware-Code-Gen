#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> p(n + 1);
    for(int i = 1; i <= n; ++i){
        cin >> p[i];
    }

    ll ans = 0;
    for(int i = 1; i <= n; ++i){
        if(p[i] == i){
            // Find the next position j such that p[j] != j
            int j = i + 1;
            while(j <= n && p[j] == j){
                ++j;
            }
            if(j > n){
                // No such j found, this should not happen as p is a permutation
                break;
            }
            // Swap p[i] with p[j]
            swap(p[i], p[j]);
            ++ans;
        }
    }

    cout << ans << "\n";
    return 0;
}
