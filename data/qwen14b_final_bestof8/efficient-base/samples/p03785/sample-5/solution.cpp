#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    long long C, K;
    cin >> N >> C >> K;
    
    vector<long long> T(N);
    for(auto &t : T)
        cin >> t;
    
    sort(T.begin(), T.end());
    
    long long ans = 0;
    for(int i = 0; i < N;){
        long long start = T[i];
        long long end = start + K;
        long long count = 0;
        
        while(i < N && T[i] <= end){
            count++;
            i++;
            
            if(count == C){
                ans++;
                count = 0;
                start = T[i];
                end = start + K;
            }
        }
        
        if(count > 0){
            ans++;
        }
    }
    
    cout << ans << "\n";
    return 0;
}
