#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for(auto &x : a) cin >> x;

    vector<int> freq(100001, 0);
    for(int x : a) freq[x]++;

    int max_count = 0;
    for(int i = 0; i <= 100000; ++i){
        int count = freq[i];
        if(i > 0) count += freq[i-1];
        if(i < 100000) count += freq[i+1];
        max_count = max(max_count, count);
    }

    cout << max_count << '\n';
}
