#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<ll> a(n);
    for(auto &x:a) cin >> x;
    vector<ll> m;
    for(int i=0;i<n;i++){
        multiset<ll> s;
        for(int j=i;j<n;j++){
            s.insert(a[j]);
            if((j-i+1)%2==1){
                auto it = s.begin();
                advance(it,(j-i+1)/2);
                m.push_back(*it);
            }
        }
    }
    sort(m.begin(),m.end());
    int mid = m.size()/2;
    cout << m[mid] << "\n";
}
