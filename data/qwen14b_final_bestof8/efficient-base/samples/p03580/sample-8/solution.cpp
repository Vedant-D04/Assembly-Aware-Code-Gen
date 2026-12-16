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
    int count = 0;
    for(int i=0; i<N; ++i){
        if(s[i] == '1'){
            count++;
        } else {
            if(count >= 2){
                ans += count / 2;
                count = count % 2;
            }
        }
    }
    ans += count / 2;

    cout << ans << '\n';
    return 0;
}
