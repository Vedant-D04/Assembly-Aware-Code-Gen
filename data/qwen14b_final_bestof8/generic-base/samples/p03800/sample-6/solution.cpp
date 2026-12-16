#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    string s;
    cin >> s;

    string result(n, 'S');
    bool possible = true;

    for(int i = 0; i < n && possible; ++i){
        char left = (i == 0 ? result[n-1] : result[i-1]);
        char right = (i == n-1 ? result[0] : result[i+1]);

        if(s[i] == 'o'){
            if(left != right){
                possible = false;
            }
        }else{
            if(left == right){
                possible = false;
            }
        }

        if(!possible){
            cout << "-1\n";
            return 0;
        }
    }

    if(!possible){
        cout << "-1\n";
    }else{
        cout << result << "\n";
    }

    return 0;
}
