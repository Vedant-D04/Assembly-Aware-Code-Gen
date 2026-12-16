#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<int> p(N+1);
    for(int i=1;i<=N;++i){
        cin >> p[i];
    }
    int ans = 0;
    for(int i=1;i<=N;++i){
        if(p[i] == i){
            ++ans;
            swap(p[i], p[i+1]);
        }
    }
    cout << ans;
}
