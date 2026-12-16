#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n,m;
    string s,t;
    cin >> n >> m >> s >> t;
    
    // Calculate the least common multiple (LCM) of n and m
    ll lcm = (ll)n * m / __gcd(n,m);
    
    // Check if the concatenated characters of lcm length can form s and t
    bool possible = true;
    for(int i=0;i<n && possible;i++){
        for(int j=i;j<lcm;j+=n){
            if(s[i] != t[j/m]){
                possible = false;
                break;
            }
        }
    }
    
    if(!possible){
        cout << "-1\n";
        return 0;
    }
    
    // The length of the shortest good string is the LCM of n and m
    cout << lcm << "\n";
    return 0;
}
