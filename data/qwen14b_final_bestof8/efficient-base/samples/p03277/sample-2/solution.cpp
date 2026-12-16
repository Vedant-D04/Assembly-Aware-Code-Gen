#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<ll> a(n);
    for(auto &x: a) cin >> x;

    vector<ll> medians;
    for(int i=0; i<n; ++i){
        multiset<ll> window;
        for(int j=i; j<n; ++j){
            window.insert(a[j]);
            if(window.size() % 2 == 1){
                auto it = window.begin();
                advance(it, window.size()/2);
                medians.push_back(*it);
            }
        }
    }

    sort(medians.begin(), medians.end());
    int median_index = medians.size() / 2;
    cout << medians[median_index] << '\n';

    return 0;
}
