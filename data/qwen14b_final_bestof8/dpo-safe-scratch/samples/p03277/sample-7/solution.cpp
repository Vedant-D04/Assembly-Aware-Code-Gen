#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> a(n);
    for(auto &x: a){
        cin >> x;
    }

    // To store all medians
    vector<int> medians;

    // Sliding window median calculation
    for(int l=0; l<n; l++){
        multiset<int> window;
        for(int r=l; r<n; r++){
            window.insert(a[r]);
            int size = r - l + 1;
            auto it = window.begin();
            advance(it, size / 2);
            medians.push_back(*it);
        }
    }

    // Sort the medians
    sort(medians.begin(), medians.end());

    // Find the median of medians
    int total_medians = medians.size();
    cout << medians[total_medians / 2] << "\n";

    return 0;
}
