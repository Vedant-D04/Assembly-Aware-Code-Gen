#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> a(N);
    for(auto &x : a) cin >> x;

    map<int, int> freq;
    for(int x : a) freq[x]++;

    int max_count = 0;
    for(const auto &[x, count] : freq) {
        int new_count = count;
        for(int dx = -1; dx <= 1; ++dx) {
            int target = x + dx;
            if(target >= 0 && target < 100000) {
                new_count += freq[target];
            }
        }
        max_count = max(max_count, new_count);
    }

    cout << max_count << '\n';

    return 0;
}
