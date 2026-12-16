#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    string s;
    cin >> s;
    vector<char> res(n);
    // Try assigning the first animal as a sheep
    res[0] = 'S';
    for(int i = 1; i < n; ++i){
        if(s[i-1] == 'o'){
            if(res[i-1] == 'S') res[i] = 'S';
            else res[i] = 'W';
        }
        else{
            if(res[i-1] == 'S') res[i] = 'W';
            else res[i] = 'S';
        }
    }
    // Check if the last animal's answer is consistent
    if((res[0] == res[n-1] && s[n-1] == 'x') || (res[0] != res[n-1] && s[n-1] == 'o')){
        cout << "-1\n";
        return 0;
    }
    // Output the result
    for(char c : res) cout << c;
    cout << "\n";
    return 0;
}
