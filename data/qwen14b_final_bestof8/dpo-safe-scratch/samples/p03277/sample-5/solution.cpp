#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    vector<long long> a(N);
    for(auto &x : a) cin >> x;
    
    vector<long long> medians;
    for(int i = 0; i < N; ++i){
        multiset<long long> s;
        for(int j = i; j < N; ++j){
            s.insert(a[j]);
            if((j-i+1)%2==1)
                medians.push_back(*next(s.begin(), (j-i)/2));
            else
                medians.push_back(*next(s.begin(), (j-i)/2));
        }
    }
    
    sort(medians.begin(), medians.end());
    cout << medians[medians.size()/2] << "\n";
}
