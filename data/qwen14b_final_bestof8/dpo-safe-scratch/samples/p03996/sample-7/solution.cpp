#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    int q;
    cin >> q;
    vector<int> op(q);
    for(int &x:op) cin >> x;
    vector<vector<int>> arr(n,vector<int>(m));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            arr[i][j] = j+1;
        }
    }
    vector<int> last(m+1,-1);
    for(int i=0;i<q;i++){
        int x = op[i];
        if(last[x] != -1){
            for(int j=0;j<n;j++){
                rotate(arr[j].begin(),arr[j].begin()+last[x],arr[j].end());
            }
        }
        last[x] = 0;
        for(int j=0;j<n;j++){
            rotate(arr[j].begin(),arr[j].begin()+1,arr[j].end());
        }
    }
    for(int i=1;i<=m;i++){
        last[i] = -1;
    }
    for(int i=q-1;i>=0;i--){
        int x = op[i];
        if(last[x] != -1){
            for(int j=0;j<n;j++){
                rotate(arr[j].begin(),arr[j].begin()+last[x],arr[j].end());
            }
        }
        last[x] = m-1;
        for(int j=0;j<n;j++){
            rotate(arr[j].rbegin(),arr[j].rbegin()+1,arr[j].rend());
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(arr[i][j] != j+1){
                cout << "No\n";
                return 0;
            }
        }
    }
    cout << "Yes\n";
}
