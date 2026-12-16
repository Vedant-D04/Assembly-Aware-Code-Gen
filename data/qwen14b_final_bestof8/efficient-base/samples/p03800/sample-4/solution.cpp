#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    string s;
    cin >> s;
    
    vector<char> ans(N);
    bool possible = true;
    
    // Try assigning the first animal as a sheep
    ans[0] = 'S';
    for(int i = 1; i < N; ++i){
        if(s[i-1] == 'o'){
            // Same species
            ans[i] = ans[i-1];
        }else{
            // Different species
            ans[i] = (ans[i-1] == 'S') ? 'W' : 'S';
        }
    }
    
    // Check consistency with the last animal
    if(s[N-1] == 'o' && ans[N-1] != ans[0]){
        possible = false;
    }else if(s[N-1] == 'x' && ans[N-1] == ans[0]){
        possible = false;
    }
    
    if(possible){
        for(char c : ans){
            cout << c;
        }
        cout << '\n';
    }else{
        cout << "-1\n";
    }
    
    return 0;
}
