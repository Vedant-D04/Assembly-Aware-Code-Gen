#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for(int &x : a) cin >> x;

    // Multiset to keep track of medians
    multiset<int> medians;
    // Multiset to keep track of all subarray medians
    multiset<int> all_medians;

    // Sliding window approach to find medians of all subarrays
    for(int i = 0; i < n; ++i){
        multiset<int> window;
        for(int j = i; j < n; ++j){
            window.insert(a[j]);
            auto it = window.begin();
            advance(it, window.size() / 2);
            int median = *it;
            medians.insert(median);
            all_medians.insert(median);
        }
    }

    // Find the median of medians
    auto it = all_medians.begin();
    advance(it, all_medians.size() / 2);
    cout << *it << '\n';

    return 0;
}
