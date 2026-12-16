#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    vector<int> p(N);
    for(int i = 0; i < N; ++i){
        cin >> p[i];
    }
    
    int ans = 0;
    for(int i = 0; i < N; ++i){
        if(p[i] == i + 1){
            continue;
        }
        int j = i + 1;
        while(j < N && p[j] != i + 1){
            ++j;
        }
        for(int k = j; k > i; --k){
            swap(p[k], p[k - 1]);
            ++ans;
        }
    }
    
    cout << ans << '\n';
}
