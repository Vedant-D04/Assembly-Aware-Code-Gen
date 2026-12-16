#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<int> a(n);
    for(int &x : a) cin >> x;
    
    const int MAX_VAL = 100000;
    vector<int> freq(MAX_VAL + 2, 0);
    
    // Calculate the frequency of each number in the original sequence
    for(int x : a) freq[x]++;
    
    int max_count = 0;
    
    // Calculate the maximum possible frequency by considering the effect of adjustments
    for(int x = 0; x <= MAX_VAL; ++x){
        int current_count = freq[x] + freq[x-1] + freq[x+1];
        max_count = max(max_count, current_count);
    }
    
    cout << max_count << "\n";
    
    return 0;
}
