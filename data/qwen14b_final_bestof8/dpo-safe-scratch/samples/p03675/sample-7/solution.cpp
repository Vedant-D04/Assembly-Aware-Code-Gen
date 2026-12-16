#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n);
    for(int i=0;i<n;i++){
        cin >> a[i];
    }
    deque<int> dq;
    for(int i=n-1;i>=0;i--){
        dq.push_front(a[i]);
        reverse(dq.begin(),dq.end());
    }
    for(int i=0;i<n;i++){
        cout << dq[i] << (i==n-1?"\n":" ");
    }
}
