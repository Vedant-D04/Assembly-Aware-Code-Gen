#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n);
    for(auto &x:a) cin >> x;
    vector<int> medians;
    for(int i=0;i<n;i++){
        multiset<int> s;
        for(int j=i;j<n;j++){
            s.insert(a[j]);
            if(s.size()&1){
                medians.push_back(*next(s.begin(),s.size()/2));
            } else {
                medians.push_back(*next(s.begin(),s.size()/2-1));
            }
        }
    }
    nth_element(medians.begin(),medians.begin()+medians.size()/2,medians.end());
    cout << medians[medians.size()/2] << "\n";
}
