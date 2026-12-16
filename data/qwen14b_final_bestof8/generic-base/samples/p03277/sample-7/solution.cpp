#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for(int &x : a) cin >> x;
    map<int, int> freq;
    int mid = (n * (n + 1)) / 2 / 2 + 1;
    int current_median = 0;
    int left_count = 0, right_count = 0;
    for(int i = 0; i < n; ++i){
        freq[a[i]]++;
        if(freq[a[i]] == 1) right_count++;
        if(right_count > left_count){
            current_median = a[i];
            left_count++;
            right_count--;
        }
        if(mid == 0){
            cout << current_median << '\n';
            return 0;
        }
        mid -= left_count;
    }
    cout << current_median << '\n';
}
