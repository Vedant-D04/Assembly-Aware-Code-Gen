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
            // Find the next element that is not in its correct position
            int j = i+1;
            while(j <= N && p[j] == j){
                ++j;
            }
            if(j > N){
                break; // No more elements to swap
            }
            // Swap p[i] with p[j]
            swap(p[i], p[j]);
            ++ans;
        }
    }
    
    cout << ans << '\n';
    return 0;
}
