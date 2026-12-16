#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    ll n = s.size();
    ll m = t.size();

    // If t is longer than s repeated 100 times, it's impossible
    if(m > 100 * n){
        cout << "-1\n";
        return 0;
    }

    // Create a map to store the positions of each character in s
    vector<vector<ll>> pos(26);
    for(ll i = 0; i < n; ++i){
        pos[s[i] - 'a'].push_back(i);
    }

    // Check if t is a subsequence of s repeated multiple times
    ll i = 0; // Current position in t
    ll j = 0; // Number of times s is repeated
    while(i < m){
        bool found = false;
        for(auto p : pos[t[i] - 'a']){
            if(p + j * n >= 100 * n){
                break;
            }
            if(p + j * n >= i){
                found = true;
                i++;
                break;
            }
        }
        if(!found){
            cout << "-1\n";
            return 0;
        }
        if(i == m){
            break;
        }
        j++;
    }

    // Calculate the minimum i
    ll min_i = (i - 1) / n + 1;
    cout << min_i << "\n";

    return 0;
}
