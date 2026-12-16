#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    cin >> N;
    string s;
    cin >> s;
    int ans = 0;
    int count1 = 0;
    for(int i=0;i<N;i++){
        if(s[i] == '1'){
            count1++;
        }
        else if(count1 >= 2){
            ans += count1 / 2;
            count1 -= count1 / 2 * 2;
        }
    }
    cout << ans;
}
