#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string s;
    cin >> s;

    // Check if there is a valid assignment
    vector<char> ans(N);
    bool valid = true;

    // Try starting with sheep at position 0
    ans[0] = 'S';
    for(int i = 1; i < N; ++i){
        if(s[i-1] == 'o'){
            if(ans[i-1] == 'S') ans[i] = 'S';
            else ans[i] = 'W';
        }else{
            if(ans[i-1] == 'S') ans[i] = 'W';
            else ans[i] = 'S';
        }
    }
    if(s[N-1] != ('o' + 'S' - ans[N-1] + ans[0])){
        valid = false;
    }

    if(!valid){
        // Try starting with wolf at position 0
        ans[0] = 'W';
        valid = true;
        for(int i = 1; i < N; ++i){
            if(s[i-1] == 'o'){
                if(ans[i-1] == 'S') ans[i] = 'S';
                else ans[i] = 'W';
            }else{
                if(ans[i-1] == 'S') ans[i] = 'W';
                else ans[i] = 'S';
            }
        }
        if(s[N-1] != ('o' + 'S' - ans[N-1] + ans[0])){
            valid = false;
        }
    }

    if(valid){
        for(char c : ans) cout << c;
        cout << '\n';
    }else{
        cout << "-1\n";
    }

    return 0;
}
