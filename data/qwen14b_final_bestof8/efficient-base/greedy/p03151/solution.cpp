#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    
    vector<long long> a(n), b(n);
    for(auto &x : a) cin >> x;
    for(auto &x : b) cin >> x;
    
    long long sum_a = accumulate(a.begin(), a.end(), 0LL);
    long long sum_b = accumulate(b.begin(), b.end(), 0LL);
    
    if(sum_a < sum_b){
        cout << "-1\n";
        return 0;
    }
    
    vector<pair<long long, long long>> diff;
    for(int i = 0; i < n; ++i){
        if(a[i] > b[i]){
            diff.emplace_back(a[i] - b[i], b[i]);
        }
    }
    
    sort(diff.rbegin(), diff.rend());
    
    long long current_sum = sum_a;
    int changes = 0;
    
    for(const auto &[excess, required] : diff){
        if(current_sum >= sum_b){
            break;
        }
        long long needed = min(excess, sum_b - current_sum);
        current_sum += needed;
        changes++;
    }
    
    if(current_sum < sum_b){
        cout << "-1\n";
    } else {
        cout << changes << "\n";
    }
    
    return 0;
}
