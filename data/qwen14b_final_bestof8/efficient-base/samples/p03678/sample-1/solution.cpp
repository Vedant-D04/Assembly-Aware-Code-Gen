#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    long long l, r;
    cin >> S >> l >> r;

    int n = S.size();
    long long len = r - l + 1;

    // Calculate the effective range within one period of S
    long long start = (l - 1) % n;
    long long end = (r - 1) % n;

    // If the range spans across the boundary of S
    if(start > end){
        len -= n;
        end += n;
    }

    // Count characters in the effective range
    vector<int> count(26, 0);
    for(long long i = start; i <= end; ++i){
        count[S[i] - 'a']++;
    }

    // If the range spans across multiple periods
    if(len > n){
        int full_periods = len / n;
        for(char c : S){
            count[c - 'a'] += full_periods;
        }
    }

    // Output the counts
    for(int c : count){
        cout << c << ' ';
    }
    cout << '\n';

    return 0;
}
