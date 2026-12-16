#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> a(N);
    for(int &x : a) cin >> x;

    // Calculate the frequency of each number
    const int MAX_VAL = 100000;
    vector<int> freq(MAX_VAL * 2 + 1, 0);
    for(int x : a){
        freq[x]++;
    }

    // Calculate the prefix sum of frequencies
    vector<int> prefix_sum(freq.size() + 1, 0);
    for(int i = 0; i < freq.size(); ++i){
        prefix_sum[i + 1] = prefix_sum[i] + freq[i];
    }

    int max_count = 0;
    for(int i = 0; i < freq.size(); ++i){
        // Calculate the maximum count if we choose i as X
        int count = prefix_sum[i + 1] + (prefix_sum.back() - prefix_sum[i]);
        max_count = max(max_count, count);
    }

    cout << max_count << '\n';
    return 0;
}
