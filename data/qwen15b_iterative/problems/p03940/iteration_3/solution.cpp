#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

int main() {
    int N, E, T;
    cin >> N >> E >> T;
    
    vector<int> x(N);
    for (int i = 0; i < N; ++i) {
        cin >> x[i];
    }
    
    // Sort the positions of the bears
    sort(x.begin(), x.end());
    
    // Calculate the total distance between consecutive bears
    long long ans = accumulate(x.begin(), x.end() - 1, 0LL, [](long long sum, int val) {
        return sum + abs(val - next(val));
    });
    
    // Add the remaining distance to the exit
    ans += (E - x.back()) * T;
    
    cout << ans << endl;
    
    return 0;
}
