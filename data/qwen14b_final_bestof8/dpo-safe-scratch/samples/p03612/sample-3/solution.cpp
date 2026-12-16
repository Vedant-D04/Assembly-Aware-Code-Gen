#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> p(n);
    for(int i=0;i<n;i++) cin >> p[i];
    int ans = 0;
    for(int i=0;i<n;i++){
        if(p[i] == i+1){
            // find the next element which is not in its correct position
            int j = i+1;
            while(j<n && p[j] == j+1) j++;
            if(j == n) break; // no more elements to swap
            // swap p[i] with p[j]
            swap(p[i], p[j]);
            ans++;
        }
    }
    cout << ans;
}
