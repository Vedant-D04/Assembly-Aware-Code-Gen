#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string s;
    cin >> s;

    vector<char> ans(N, ' ');
    ans[0] = 'S'; // Start with a sheep

    for(int i = 1; i < N; ++i){
        if(s[i-1] == 'o'){
            ans[i] = ans[i-1];
        }else{
            ans[i] = (ans[i-1] == 'S') ? 'W' : 'S';
        }
    }

    // Check consistency with the last element
    if(s[N-1] == 'o'){
        if(ans[N-1] != ans[0]){
            cout << "-1\n";
            return 0;
        }
    }else{
        if(ans[N-1] == ans[0]){
            cout << "-1\n";
            return 0;
        }
    }

    for(char c : ans){
        cout << c;
    }
    cout << '\n';

    return 0;
}
