#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    string s, t;
    cin >> s >> t;
    
    int m = s.size(), n = t.size();
    
    // Find the minimum i such that t is a subsequence of the first i characters in s'
    
    int i = 0, j = 0;
    while(i < m * 100 && j < n){
        if(s[i % m] == t[j]){
            j++;
        }
        i++;
    }
    
    if(j == n){
        cout << i << "\n";
    } else {
        cout << "-1\n";
    }
    
    return 0;
}
