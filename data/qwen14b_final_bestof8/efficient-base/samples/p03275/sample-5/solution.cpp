#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    
    vector<int> a(n);
    for(int &x : a){
        cin >> x;
    }
    
    multiset<int> medians;
    priority_queue<int> left;
    priority_queue<int, vector<int>, greater<>> right;
    
    for(int i = 0; i < n; ++i){
        left.push(a[i]);
        right.push(left.top());
        left.pop();
        
        if(right.size() > left.size()){
            left.push(right.top());
            right.pop();
        }
        
        if(left.size() == right.size()){
            medians.insert(left.top());
        } else {
            medians.insert(right.top());
        }
    }
    
    for(int i = 1; i < n; ++i){
        priority_queue<int> new_left = left;
        priority_queue<int, vector<int>, greater<>> new_right = right;
        
        for(int j = i; j < n; ++j){
            if(!new_left.empty() && a[j] <= new_left.top()){
                new_left.push(a[j]);
            } else {
                new_right.push(a[j]);
            }
            
            if(new_right.size() > new_left.size()){
                new_left.push(new_right.top());
                new_right.pop();
            }
            
            if(new_left.size() == new_right.size()){
                medians.insert(new_left.top());
            } else {
                medians.insert(new_right.top());
            }
        }
    }
    
    auto it = medians.begin();
    advance(it, medians.size() / 2);
    cout << *it << '\n';
    
    return 0;
}
