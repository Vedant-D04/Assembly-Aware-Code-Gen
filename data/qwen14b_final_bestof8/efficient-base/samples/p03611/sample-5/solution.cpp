#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> a(N);
    for(int &x : a) cin >> x;

    map<int, int> freq;
    for(int x : a) {
        freq[x]++;
        if(x > 0) freq[x-1]++;
        if(x < 100000) freq[x+1]++;
    }

    int max_count = 0;
    for(const auto &[_, count] : freq) {
        if(count > max_count) max_count = count;
    }

    cout << max_count << '\n';

    return 0;
}
