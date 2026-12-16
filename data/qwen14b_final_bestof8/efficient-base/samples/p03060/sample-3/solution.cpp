#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> v(n), c(n);
    for(int &x : v) cin >> x;
    for(int &x : c) cin >> x;

    const int MAX = 1 << n;
    int max_diff = 0;

    for(int mask = 1; mask < MAX; ++mask){
        int sum_v = 0, sum_c = 0;
        for(int i = 0; i < n; ++i){
            if(mask & (1 << i)){
                sum_v += v[i];
                sum_c += c[i];
            }
        }
        max_diff = max(max_diff, sum_v - sum_c);
    }

    cout << max_diff << '\n';
    return 0;
}
