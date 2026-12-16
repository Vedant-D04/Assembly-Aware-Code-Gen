#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    string S;
    cin >> S;
    ll l, r;
    cin >> l >> r;
    
    int n = S.size();
    string A = S.substr(0, n/2);
    string B = S.substr(n/2);
    
    // Find the period of the repeating pattern
    int period = 0;
    for(int i = 0; i < n/2; ++i){
        if(A[i] != B[i]){
            period = i + 1;
            break;
        }
    }
    if(period == 0) period = n/2;
    
    // The full period of the repeating pattern
    string full_period = A + B;
    int full_period_size = full_period.size();
    
    // Count occurrences in the repeating pattern
    vector<int> count(26, 0);
    for(char c : full_period){
        count[c - 'a']++;
    }
    
    // Calculate the number of full periods in the range [l, r]
    ll left = l - 1;
    ll right = r;
    ll full_periods_left = left / full_period_size;
    ll full_periods_right = right / full_period_size;
    ll partial_left = left % full_period_size;
    ll partial_right = right % full_period_size;
    
    // Total count in full periods
    vector<int> total_count(26, 0);
    for(int i = 0; i < 26; ++i){
        total_count[i] = count[i] * (full_periods_right - full_periods_left);
    }
    
    // Count in the partial left part
    if(partial_left > 0){
        for(int i = partial_left; i < full_period_size; ++i){
            total_count[full_period[i] - 'a']++;
        }
    }
    
    // Count in the partial right part
    if(partial_right > 0){
        for(int i = 0; i < partial_right; ++i){
            total_count[full_period[i] - 'a']++;
        }
    }
    
    // Output the result
    for(int i = 0; i < 26; ++i){
        cout << total_count[i] << " ";
    }
    cout << "\n";
    
    return 0;
}
