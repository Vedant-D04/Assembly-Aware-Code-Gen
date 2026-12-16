#include <bits/stdc++.h>
using namespace std;

int main(){
    int n,m;
    cin >> n >> m;
    string s,t;
    cin >> s >> t;
    
    // Find the Least Common Multiple (LCM) of n and m
    int lcm = (n * m) / __gcd(n, m);
    
    // Check if we can construct such a string
    bool possible = true;
    for(int i=0; i<lcm; i++){
        if(i % n == 0){
            if(s[i/n] != t[i/m]){
                possible = false;
                break;
            }
        }
    }
    
    // If possible, print the length of the shortest good string
    if(possible){
        cout << lcm;
    } else {
        cout << -1;
    }
    return 0;
}
