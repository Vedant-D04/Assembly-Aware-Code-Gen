#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct MedianFinder {
    multiset<ll> small, large;
    
    void addNum(ll num) {
        if (small.empty() || num <= *rbegin(small)) {
            small.insert(num);
        } else {
            large.insert(num);
        }
        
        if (small.size() > large.size() + 1) {
            large.insert(*rbegin(small));
            small.erase(prev(end(small)));
        } else if (large.size() > small.size()) {
            small.insert(*begin(large));
            large.erase(begin(large));
        }
    }
    
    ll findMedian() {
        return *rbegin(small);
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    vector<int> a(N);
    for(auto &x : a) cin >> x;
    
    vector<int> medians;
    for(int i = 0; i < N; ++i){
        MedianFinder mf;
        for(int j = i; j < N; ++j){
            mf.addNum(a[j]);
            medians.push_back(mf.findMedian());
        }
    }
    
    nth_element(begin(medians), begin(medians) + medians.size()/2, end(medians));
    cout << medians[medians.size()/2] << '\n';
    
    return 0;
}
