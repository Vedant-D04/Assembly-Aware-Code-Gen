#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> p(n);
    for(int i = 0; i < n; ++i) {
        cin >> p[i];
    }

    int correct_positions = 0;
    for(int i = 0; i < n; ++i) {
        if(p[i] == i + 1) {
            ++correct_positions;
        }
    }

    int min_swaps = n - correct_positions;
    cout << min_swaps;

    return 0;
}
