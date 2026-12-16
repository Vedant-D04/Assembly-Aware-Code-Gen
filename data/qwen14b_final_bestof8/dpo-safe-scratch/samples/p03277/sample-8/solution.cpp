#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<long long> a(n);
    for(auto &x: a) cin >> x;
    
    multiset<long long> s;
    vector<long long> medians;
    
    for(int i = 0; i < n; ++i){
        s.insert(a[i]);
        if(s.size() % 2 == 1)
            medians.push_back(*next(s.begin(), s.size()/2));
        else
            medians.push_back(*next(s.begin(), s.size()/2 - 1));
        
        for(int j = i+1; j < n; ++j){
            s.insert(a[j]);
            if(s.size() % 2 == 1)
                medians.push_back(*next(s.begin(), s.size()/2));
            else
                medians.push_back(*next(s.begin(), s.size()/2 - 1));
        }
        
        s.clear();
    }
    
    nth_element(medians.begin(), medians.begin() + medians.size()/2, medians.end());
    cout << medians[medians.size()/2] << "\n";
}
