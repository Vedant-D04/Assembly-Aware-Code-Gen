#include<bits/stdc++.h>
#define range(i,a,b) for(int i = (a); i < (b); i++)
#define rep(i,b) range(i,0,b)
#define all(a) (a).begin(), (a).end()
#define debug(x) cout << "debug " << x << '\n';
#define INF (1 << 30)
using namespace std;

const int kN = 11000;

void primeNumber(bool prime[kN], vector<int> &p, long long prefix_sum[kN]) {
    rep(i,kN) prime[i] = true;
    prime[0] = prime[1] = false;
    rep(i,kN){
        if(prime[i]){
            p.push_back(i);
            for(int j = i + i; j < kN; j+=i){
                prime[j] = false;
            }
        }
    }
    prefix_sum[0] = 0;
    for(int i = 1; i < p.size(); i++) {
        prefix_sum[i] = prefix_sum[i-1] + p[i-1];
    }
}

int main(){
    bool prime[kN];
    vector<int> p;
    long long prefix_sum[kN];
    primeNumber(prime, p, prefix_sum);

    int n;
    while(cin >> n, n){
        int ans = 0;
        for(int i = 0; i < p.size() && p[i] <= n; i++){
            for(int j = i; j < p.size() && prefix_sum[j] - prefix_sum[i] <= n; j++){
                if(prefix_sum[j] - prefix_sum[i] == n) {
                    ans++;
                }
            }
        }
        cout << ans << '\n';
    }
}
