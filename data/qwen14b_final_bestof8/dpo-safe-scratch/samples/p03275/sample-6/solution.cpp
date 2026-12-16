#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

typedef long long ll;

int main(){
    int n;
    cin >> n;
    vector<int> a(n);
    for(int i=0;i<n;i++) cin >> a[i];
    
    set<ll> medians;
    
    for(int i=0;i<n;i++){
        multiset<int> window;
        for(int j=i;j<n;j++){
            window.insert(a[j]);
            if(window.size() % 2 == 1){
                auto it = window.begin();
                advance(it, window.size()/2);
                medians.insert(*it);
            }
        }
    }
    
    int m = medians.size();
    auto it = medians.begin();
    advance(it, m/2);
    cout << *it << endl;
}
