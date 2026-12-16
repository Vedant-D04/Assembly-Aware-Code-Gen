#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    string s;
    cin >> s;
    
    vector<char> result(N, ' ');
    
    // Try assigning the first animal as sheep
    result[0] = 'S';
    bool valid = true;
    
    for(int i = 1; i < N; ++i){
        if(s[i-1] == 'o'){
            if(result[i-1] == 'S') result[i] = 'S';
            else result[i] = 'W';
        } else {
            if(result[i-1] == 'S') result[i] = 'W';
            else result[i] = 'S';
        }
        
        if(i > 1 && result[i] != result[i-2]){
            valid = false;
            break;
        }
    }
    
    // Check the last animal with the first one
    if(valid){
        if(s[N-1] == 'o'){
            if(result[0] == 'S' && result[N-1] != 'S') valid = false;
            if(result[0] == 'W' && result[N-1] != 'W') valid = false;
        } else {
            if(result[0] == 'S' && result[N-1] != 'W') valid = false;
            if(result[0] == 'W' && result[N-1] != 'S') valid = false;
        }
    }
    
    if(valid){
        for(char c : result) cout << c;
        cout << '\n';
    } else {
        cout << "-1\n";
    }
    
    return 0;
}
