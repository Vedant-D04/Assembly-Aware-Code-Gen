#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    string s;
    cin >> N >> s;
    
    int ones = 0, twos = 0;
    for (char c : s) {
        if (c == '1') {
            ++twos;
            if (twos >= 3) {
                --ones;
                --twos;
                ++ones;
            }
        } else {
            twos = min(ones, twos);
            ones = 0;
        }
    }
    
    cout << ones << '\n';
    return 0;
}
