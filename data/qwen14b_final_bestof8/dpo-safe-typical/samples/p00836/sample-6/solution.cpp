#include<bits/stdc++.h>
#define range(i,a,b) for(int i = (a); i < (b); i++)
#define rep(i,b) range(i,0,b)
#define all(a) (a).begin(), (a).end()
#define debug(x) cout << "debug " << x << '\n';
#define INF (1 << 30)
using namespace std;

const int kN = 11000;

void primeNumber(bool prime[kN], vector<int> &p) {
    rep(i,kN) prime[i] = 1;
    prime[0] = prime[1] = 0;
    for(int i = 2; i * i < kN; i++) {
        if(prime[i]) {
            for(int j = i * i; j < kN; j += i) {
                prime[j] = 0;
            }
        }
    }
    for(int i = 2; i < kN; i++) {
        if(prime[i]) {
            p.push_back(i);
        }
    }
}

int main() {
    bool prime[kN];
    vector<int> p;
    primeNumber(prime, p);

    int n;
    while(cin >> n, n) {
        int ans = 0;
        for(int start = 0; start < p.size(); start++) {
            if(p[start] > n) break;
            int sum = 0;
            for(int end = start; end < p.size(); end++) {
                sum += p[end];
                if(sum > n) break;
                if(sum == n) ans++;
            }
        }
        cout << ans << '\n';
    }
}
