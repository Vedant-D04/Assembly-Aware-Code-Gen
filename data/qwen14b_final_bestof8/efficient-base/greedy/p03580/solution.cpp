#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string s;
    cin >> s;

    int ans = 0;
    int ones = 0;
    int zeros = 0;

    for(int i = 0; i < N; ++i){
        if(s[i] == '1'){
            if(zeros > 0 && ones > 0){
                ans += min(ones, zeros);
                ones -= min(ones, zeros);
                zeros -= min(ones, zeros);
            }
            ones++;
        } else {
            zeros++;
        }
    }

    cout << ans << '\n';
    return 0;
}
