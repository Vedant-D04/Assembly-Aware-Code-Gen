#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, E, T;
    cin >> N >> E >> T;
    
    vector<int> x(N);
    for (int i = 0; i < N; ++i) {
        cin >> x[i];
    }
    
    sort(x.begin(), x.end());
    
    long long ans = 0;
    for (int i = 0; i < N - 1; ++i) {
        ans += abs(x[i] - x[i + 1]);
    }
    
    ans += (E - x[N - 1]) * T;
    
    cout << ans << endl;
    
    return 0;
}
