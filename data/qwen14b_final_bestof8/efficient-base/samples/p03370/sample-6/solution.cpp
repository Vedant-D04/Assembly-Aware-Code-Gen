#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, X;
    cin >> N >> X;

    vector<int> m(N);
    for(auto &x: m) cin >> x;

    // Sort the array to maximize the number of additional doughnuts we can make
    sort(m.begin(), m.end());

    // First, make one of each type
    int total_made = N;
    X -= accumulate(m.begin(), m.end(), 0);

    // Now, try to make as many additional doughnuts as possible
    // We start with the smallest doughnut and try to make more of them
    int additional_doughnuts = 0;
    for(int i = 0; i < N; ++i){
        additional_doughnuts += X / m[i];
        X %= m[i];
    }

    cout << total_made + additional_doughnuts << '\n';

    return 0;
}
