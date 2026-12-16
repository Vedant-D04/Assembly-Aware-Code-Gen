#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    long long asum = 0, bsum = 0;
    
    for(int i=0;i<n;i++){
        cin >> a[i];
        asum += a[i];
    }
    
    for(int i=0;i<n;i++){
        cin >> b[i];
        bsum += b[i];
    }
    
    if(asum != bsum){
        cout << "-1\n";
        return 0;
    }
    
    priority_queue<int> pq;
    int cnt = 0, needsum = 0;
    
    for(int i=0;i<n;i++){
        if(a[i] > b[i]){
            pq.push(a[i] - b[i]);
        } else if(a[i] < b[i]){
            needsum += b[i] - a[i];
            cnt++;
        }
    }
    
    while(!pq.empty() && needsum > 0){
        needsum -= pq.top();
        pq.pop();
        cnt++;
    }
    
    if(needsum > 0){
        cout << "-1\n";
    } else {
        cout << cnt << "\n";
    }
    
    return 0;
}
